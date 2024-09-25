// NUC与上C板通信

#include "serial_driver_upper.hpp"

// cpp upper include
#include <tf2/LinearMath/Quaternion.h>

#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

// packet.hpp is declared differently for upper and lower; while crc.hpp is the same.
#include "serial_driver_upper/packet.hpp"

namespace serial_driver_upper{

// constructor destructor

SerialDriverUpper::SerialDriverUpper(const rclcpp::NodeOptions & options)
: Node("serial_driver_upper", options),
  owned_ctx_{new IoContext(2)},
  serial_driver_{new drivers::serial_driver::SerialDriver(*owned_ctx_)}
{
  RCLCPP_INFO(get_logger(), "Start SerialDriverUpper!");

  getParams();

  // TF broadcaster
  timestamp_offset_ = this->declare_parameter("timestamp_offset", 0.0);
  tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);

  // Create Publisher
  latency_pub_ = this->create_publisher<std_msgs::msg::Float64>("/latency", 10);
  marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("/aiming_point", 10);

  // Detect parameter client
  detector_param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "armor_detector");

  // Tracker reset service client
  reset_tracker_client_ = this->create_client<std_srvs::srv::Trigger>("/tracker/reset");

  try {
    serial_driver_->init_port(device_name_, *device_config_);
    if (!serial_driver_->port()->is_open()) {
      serial_driver_->port()->open();
      receive_thread_ = std::thread(&SerialDriverUpper::receiveData, this);
    }
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(
      get_logger(), "Error creating serial port: %s - %s", device_name_.c_str(), ex.what());
    throw ex;
  }

  aiming_point_.header.frame_id = "odom";
  aiming_point_.ns = "aiming_point";
  aiming_point_.type = visualization_msgs::msg::Marker::SPHERE;
  aiming_point_.action = visualization_msgs::msg::Marker::ADD;
  aiming_point_.scale.x = aiming_point_.scale.y = aiming_point_.scale.z = 0.12;
  aiming_point_.color.r = 1.0;
  aiming_point_.color.g = 1.0;
  aiming_point_.color.b = 1.0;
  aiming_point_.color.a = 1.0;
  aiming_point_.lifetime = rclcpp::Duration::from_seconds(0.1);

  // Create Subscription
  test_msg_sub_ = this->create_subscription<rm_decision_interfaces::msg::TestMsg>(
    "/test_msg", rclcpp::SensorDataQoS(),
    std::bind(&SerialDriverUpper::sendData, this, std::placeholders::_1));
}

SerialDriverUpper::~SerialDriverUpper()
{
  if (receive_thread_.joinable()) {
    receive_thread_.join();
  }

  if (serial_driver_->port()->is_open()) {
    serial_driver_->port()->close();
  }

  if (owned_ctx_) {
    owned_ctx_->waitForExit();
  }
}

// 上C板下C板完全相同的函数，写在了基类SerialDriverBase里。

// 上C板下C板都有的函数名，但是定义不同。这里是上C板。
void SerialDriverUpper::receiveData()
{
  std::vector<uint8_t> header(1);
  std::vector<uint8_t> data;

  data.reserve(sizeof(ReceivePacket));

  while (rclcpp::ok()) {
    try {
      serial_driver_->port()->receive(header);

      if (header[0] == 0x5A) {
        data.resize(sizeof(ReceivePacket) - 1);
        serial_driver_->port()->receive(data);

        data.insert(data.begin(), header[0]);
        ReceivePacket packet = fromVector(data);

        bool crc_ok = txt_crc16::Verify_CRC16_Check_Sum(
          reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));

        if (crc_ok) {
          RCLCPP_INFO(get_logger(), "CRC OK!");

          // LOG [Receive] aim_xyz
          RCLCPP_INFO(get_logger(), "[Receive] aim_x %f!", packet.aim_x);
          RCLCPP_INFO(get_logger(), "[Receive] aim_y %f!", packet.aim_y);
          RCLCPP_INFO(get_logger(), "[Receive] aim_z %f!", packet.aim_z);

          // LOG [Receive] rpy
          RCLCPP_INFO(get_logger(), "[Receive] roll %f!", packet.roll);
          RCLCPP_INFO(get_logger(), "[Receive] pitch %f!", packet.pitch);
          RCLCPP_INFO(get_logger(), "[Receive] yaw %f!", packet.yaw);

          // // LOG [Receive] remote control
          // // LOG [Receive] header
          // RCLCPP_INFO(get_logger(), "[Receive] header %u!", packet.header);

          // // LOG [Receive] linear velocities
          // RCLCPP_INFO(get_logger(), "[Receive] linear_vx %f!", packet.linear_vx);
          // RCLCPP_INFO(get_logger(), "[Receive] linear_vy %f!", packet.linear_vy);
          // RCLCPP_INFO(get_logger(), "[Receive] linear_vz %f!", packet.linear_vz);

          // // LOG [Receive] angular velocities
          // RCLCPP_INFO(get_logger(), "[Receive] angular_x %f!", packet.angular_x);
          // RCLCPP_INFO(get_logger(), "[Receive] angular_y %f!", packet.angular_y);
          // RCLCPP_INFO(get_logger(), "[Receive] angular_z %f!", packet.angular_z);

          // // LOG [Receive] checksum
          // RCLCPP_INFO(get_logger(), "[Receive] checksum %u!", packet.checksum);
          
          RCLCPP_INFO(get_logger(), "----------------------------");

     


          if (!initial_set_param_ || packet.detect_color != previous_receive_color_) {
            setParam(rclcpp::Parameter("detect_color", packet.detect_color));
            previous_receive_color_ = packet.detect_color;
          }

          if (packet.reset_tracker) {
            resetTracker();
          }

          geometry_msgs::msg::TransformStamped t;
          timestamp_offset_ = this->get_parameter("timestamp_offset").as_double();
          t.header.stamp = this->now() + rclcpp::Duration::from_seconds(timestamp_offset_);
          t.header.frame_id = "odom";
          t.child_frame_id = "gimbal_link";
          tf2::Quaternion q;
          q.setRPY(packet.roll, packet.pitch, packet.yaw);
          t.transform.rotation = tf2::toMsg(q);
          tf_broadcaster_->sendTransform(t);

          if (abs(packet.aim_x) > 0.01) {
            aiming_point_.header.stamp = this->now();
            aiming_point_.pose.position.x = packet.aim_x;
            aiming_point_.pose.position.y = packet.aim_y;
            aiming_point_.pose.position.z = packet.aim_z;
            marker_pub_->publish(aiming_point_);
          }
        } else {
          RCLCPP_ERROR(get_logger(), "CRC error!");
        }
      } else {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 20, "Invalid header: %02X", header[0]);
      }
    } catch (const std::exception & ex) {
      RCLCPP_ERROR_THROTTLE(
        get_logger(), *get_clock(), 20, "Error while receiving data: %s", ex.what());
      reopenPort();
    }
  }
}

void SerialDriverUpper::sendData(const rm_decision_interfaces::msg::TestMsg::SharedPtr msg)
{
  try {
    SendPacket packet;
    packet.tracking = 1;
    packet.id = 3;
    packet.armors_num = 3;
    packet.x = 0;
    packet.y = 0;
    packet.z = 0;
    packet.yaw = 0;
    packet.vx = 0;
    packet.vy = 0;
    packet.vz = 0;
    packet.v_yaw = 0;
    packet.r1 = 0;
    packet.r2 = 0;
    packet.dz = 0;
    packet.is_stop = packet.is_stop;
    // RCLCPP_INFO(get_logger(), "[Send] stop %d!", packet.is_stop);
    packet.is_shoot = msg->is_shoot;
    packet.is_control = 0;
    txt_crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

    std::vector<uint8_t> data = toVector(packet);

    serial_driver_->port()->send(data);

  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
    reopenPort();
  }
}

// 上C板特有的函数名
void SerialDriverUpper::setParam(const rclcpp::Parameter & param)
{
  if (!detector_param_client_->service_is_ready()) {
    RCLCPP_WARN(get_logger(), "Service not ready, skipping parameter set");
    return;
  }

  if (
    !set_param_future_.valid() ||
    set_param_future_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
    RCLCPP_INFO(get_logger(), "Setting detect_color to %ld...", param.as_int());
    set_param_future_ = detector_param_client_->set_parameters(
      {param}, [this, param](const ResultFuturePtr & results) {
        for (const auto & result : results.get()) {
          if (!result.successful) {
            RCLCPP_ERROR(get_logger(), "Failed to set parameter: %s", result.reason.c_str());
            return;
          }
        }
        RCLCPP_INFO(get_logger(), "Successfully set detect_color to %ld!", param.as_int());
        initial_set_param_ = true;
      });
  }
}

void SerialDriverUpper::resetTracker()
{
  if (!reset_tracker_client_->service_is_ready()) {
    RCLCPP_WARN(get_logger(), "Service not ready, skipping tracker reset");
    return;
  }

  auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
  reset_tracker_client_->async_send_request(request);
  RCLCPP_INFO(get_logger(), "Reset tracker!");
}

}
// 上C板include
#include "rclcpp_components/register_node_macro.hpp"
// Register the component with class_loader.
// This acts as a sort of entry point, allowing the component to be discoverable when its library
// is being loaded into a running process.
RCLCPP_COMPONENTS_REGISTER_NODE(serial_driver_upper::SerialDriverUpper)
