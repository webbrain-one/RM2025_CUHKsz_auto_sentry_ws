#include <tf2/LinearMath/Quaternion.h>

#include <rclcpp/logging.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp/utilities.hpp>
#include <serial_driver/serial_driver.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

// C++ system
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "rm_serial_ext/crc.hpp"
#include "rm_serial_ext/packet.hpp"
#include "rm_serial_ext/rm_serial_ext.hpp"

namespace ext_serial_driver
{
RMSerialDriver::RMSerialDriver(const rclcpp::NodeOptions & options)
: Node("ext_serial_driver", options),
  owned_ctx_{new IoContext(4)},
  up_serial_driver_{new drivers::serial_driver::SerialDriver(*owned_ctx_)},
  down_serial_driver_{new drivers::serial_driver::SerialDriver(*owned_ctx_)}
{
  // IoContext 定义thread个数
  RCLCPP_INFO(get_logger(), "Start EXTSerialDriver!");

  getParams();

  // imu_pub_ = this->create_publisher<sensor_msgs::msg::Imu>("imu",10);
  
  all_robot_hp_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::AllRobotHP>("/all_robot_hp", 3);
  robot_status_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::RobotStatus>("/robot_status", 10);
  game_status_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::GameStatus>("/game_status", 1);
  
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
    up_serial_driver_->init_port(up_device_name_, *up_device_config_);
    if (!up_serial_driver_->port()->is_open()) {
      up_serial_driver_->port()->open();
      up_receive_thread_ = std::thread(&RMSerialDriver::receiveUpData, this);

      // LOG
      RCLCPP_INFO(get_logger(), "up serial open OK!");
    }
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(
      get_logger(), "Error creating up serial port: %s - %s", up_device_name_.c_str(), ex.what());
    throw ex;
  }

  try {
    down_serial_driver_->init_port(down_device_name_, *down_device_config_);
    if (!down_serial_driver_->port()->is_open()) {
      down_serial_driver_->port()->open();
      up_receive_thread_ = std::thread(&RMSerialDriver::receiveDownData, this);

      // LOG
      RCLCPP_INFO(get_logger(), "down serial open OK!");
    }
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(
      get_logger(), "Error creating down serial port: %s - %s", down_device_name_.c_str(), ex.what());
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
  // 这里设置一个回调而不是在 SendData() 中增加一个外层循环，是为了方便后续拓展，因为上位机发送信息给下位机肯定是通过获取话题数据
  // 详细解释：每当新的 sensor_msgs::msg::Imu 消息发布到 /imu 话题时，sendData() 函数会被调用，将消息作为参数传递给它，从而触发数据发送操作。
  // 使用时请注意修改这里~ 将 imu_sub_ 更改为你需要订阅的话题 
  // imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
  //   "/imu", rclcpp::SensorDataQoS(),
  //   std::bind(&RMSerialDriver::sendData, this, std::placeholders::_1));
  
  cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel", 100,
    std::bind(&RMSerialDriver::sendNavData, this, std::placeholders::_1));

  rc_vel_sub_ = this->create_subscription<rm_decision_interfaces::msg::TestMsg>(
    "/rc", 100,
    std::bind(&RMSerialDriver::sendRCData, this, std::placeholders::_1));

  // Create Subscription
  target_sub_ = this->create_subscription<auto_aim_interfaces::msg::Target>(
    "/tracker/target", rclcpp::SensorDataQoS(),
    std::bind(&RMSerialDriver::sendData, this, std::placeholders::_1));
}

RMSerialDriver::~RMSerialDriver()
{
  if (up_receive_thread_.joinable()) {
    up_receive_thread_.join();
  }

  if (down_receive_thread_.joinable()) {
    down_receive_thread_.join();
  }

  if (up_serial_driver_->port()->is_open()) {
    up_serial_driver_->port()->close();
  }

  if (down_serial_driver_->port()->is_open()) {
    down_serial_driver_->port()->close();
  }

  if (owned_ctx_) {
    owned_ctx_->waitForExit();
  }
}

void RMSerialDriver::receiveUpData()
{
  std::vector<uint8_t> header(1); //unsigned int (16)
  std::vector<uint8_t> data;
  data.reserve(sizeof(UpReceivePacket));

  while (rclcpp::ok()) {


    try {
      // RCLCPP_INFO(get_logger(), "[Receive] receive_header %u!", header[0]);
      up_serial_driver_->port()->receive(header);

      if (header[0] == 0x22) {

        data.resize(sizeof(UpReceivePacket) - 1);
        up_serial_driver_->port()->receive(data);

        data.insert(data.begin(), header[0]);
        UpReceivePacket packet = fromUpVector(data);

        bool crc_ok =
          ext_crc16::Verify_CRC16_Check_Sum(reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));
        if (crc_ok) {

          RCLCPP_INFO(get_logger(), "CRC OK!");

          // receive all robot hp
          all_robot_hp_.red_1_robot_hp = packet.red_1_robot_hp;
          all_robot_hp_.red_2_robot_hp = packet.red_2_robot_hp;
          all_robot_hp_.red_3_robot_hp = packet.red_3_robot_hp;
          all_robot_hp_.red_4_robot_hp = packet.red_4_robot_hp;
          all_robot_hp_.red_5_robot_hp = packet.red_5_robot_hp;
          all_robot_hp_.red_7_robot_hp = packet.red_7_robot_hp;
          all_robot_hp_.red_base_hp = packet.red_base_hp;
          all_robot_hp_.red_outpost_hp = packet.red_outpost_hp;
          all_robot_hp_.blue_1_robot_hp = packet.blue_1_robot_hp;
          all_robot_hp_.blue_2_robot_hp = packet.blue_2_robot_hp;
          all_robot_hp_.blue_3_robot_hp = packet.blue_3_robot_hp;
          all_robot_hp_.blue_4_robot_hp = packet.blue_4_robot_hp;
          all_robot_hp_.blue_5_robot_hp = packet.blue_5_robot_hp;
          all_robot_hp_.blue_7_robot_hp = packet.blue_7_robot_hp;
          all_robot_hp_.blue_base_hp = packet.blue_base_hp;
          all_robot_hp_.blue_outpost_hp = packet.blue_outpost_hp;

          all_robot_hp_pub_->publish(all_robot_hp_);

          // receive game status
          game_status_.game_progress = packet.game_progress;
          game_status_.stage_remain_time = packet.stage_remain_time;

          game_status_pub_->publish(game_status_);

          // receive robot status
          robot_status_.robot_id = packet.robot_id;
          robot_status_.current_hp = packet.current_hp;
          robot_status_.shooter_heat = packet.shooter_heat;
          robot_status_.team_color = packet.team_color;
          robot_status_.is_attacked = packet.is_attacked;

          robot_status_pub_->publish(robot_status_);
        } else {
          RCLCPP_ERROR(get_logger(), "CRC error!");
        }
      } else if(header[0] == 0x12){
        data.resize(sizeof(RCSendPacket) - 1);
        up_serial_driver_->port()->receive(data);

        data.insert(data.begin(), header[0]);
        RCSendPacket packet = fromVector(data);

        bool crc_ok =
          ext_crc16::Verify_CRC16_Check_Sum(reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));
        if (crc_ok) {

          RCLCPP_INFO(get_logger(), "CRC OK!");

          // receive rc
          rc_msg_.linear_vx = packet.linear_vx;
          rc_msg_.linear_vy = packet.linear_vy;
          rc_msg_.linear_vw = packet.linear_vw;
          rc_msg_.mode = packet.mode;

          rc_msg_pub_->publish(rc_msg_);
        } else {
          RCLCPP_ERROR(get_logger(), "CRC error!");
        }        
      }
      else {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 20, "Invalid header: %02X", header[0]);
      }
    } catch (const std::exception & ex) {
      RCLCPP_ERROR_THROTTLE(
        get_logger(), *get_clock(), 20, "Error while receiving data: %s", ex.what());
      reopenUpPort();
    }
  }
}

void RMSerialDriver::receiveDownData()
{
  std::vector<uint8_t> header(1);
  std::vector<uint8_t> data;
  data.reserve(sizeof(DownReceivePacket));

  while (rclcpp::ok()) {
    try {
      down_serial_driver_->port()->receive(header);

      if (header[0] == 0x5A) {
        data.resize(sizeof(DownReceivePacket) - 1);
        down_serial_driver_->port()->receive(data);

        data.insert(data.begin(), header[0]);
        DownReceivePacket packet = fromDownVector(data);

        bool crc_ok =
          ext_crc16::Verify_CRC16_Check_Sum(reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));
        
        if (crc_ok) {

          RCLCPP_INFO(get_logger(), "CRC OK!");

          // LOG [Receive] aim_xyz
          RCLCPP_INFO(get_logger(), "[Receive] aim_x %f!", packet.aim_x);
          RCLCPP_INFO(get_logger(), "[Receive] aim_y %f!", packet.aim_y);
          RCLCPP_INFO(get_logger(), "[Receive] aim_z %f!", packet.aim_z);
          
          // LOG [Receive] [Receive] rpy
          RCLCPP_INFO(get_logger(), "[Receive] roll %f!", packet.roll);
          RCLCPP_INFO(get_logger(), "[Receive] pitch %f!", packet.pitch);
          RCLCPP_INFO(get_logger(), "[Receive] yaw %f!", packet.yaw);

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
      reopenDownPort();
    }
  }
}

void RMSerialDriver::sendNavData(const geometry_msgs::msg::Twist msg)
{
  // while (rclcpp::ok()) {
    try {
      NavSendPacket packet;

      packet.linear_vx = msg.linear.x;
      packet.linear_vy = msg.linear.y;
      packet.linear_vz = msg.linear.z;

      packet.angular_x = msg.angular.x;
      packet.angular_y = msg.angular.y;
      packet.angular_z = msg.angular.z;

      RCLCPP_INFO(get_logger(), "linearvx %f", msg.linear.x);
      RCLCPP_INFO(get_logger(), "linearvy %f", msg.linear.y);
      RCLCPP_INFO(get_logger(), "linearvz %f", msg.linear.z);
      RCLCPP_INFO(get_logger(), "angularvx %f", msg.angular.x);
      RCLCPP_INFO(get_logger(), "angularvy %f", msg.angular.y);
      RCLCPP_INFO(get_logger(), "angularvz %f", msg.angular.z);

      ext_crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

      std::vector<uint8_t> data = toVector(packet);

      up_serial_driver_->port()->send(data);

    } catch (const std::exception & ex) {
      RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
      reopenUpPort();
    }
  // }
}

void RMSerialDriver::sendRCData(const rm_decision_interfaces::msg::TestMsg msg)
{
  // while (rclcpp::ok()) {
    try {
      RCSendPacket packet;

      packet.linear_vx = msg.linear_vx;
      packet.linear_vy = msg.linear_vy;
      packet.linear_vw = msg.linear_vw;
      packet.mode = msg.mode;

      ext_crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

      std::vector<uint8_t> data = toVector(packet);

      down_serial_driver_->port()->send(data);

    } catch (const std::exception & ex) {
      RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
      reopenDownPort();
    }
  // }
}

void RMSerialDriver::sendData(const auto_aim_interfaces::msg::Target::SharedPtr msg)
{
  const static std::map<std::string, uint8_t> id_unit8_map{
    {"", 0},  {"outpost", 0}, {"1", 1}, {"1", 1},     {"2", 2},
    {"3", 3}, {"4", 4},       {"5", 5}, {"guard", 6}, {"base", 7}};

  try {
    SendPacket packet;
    packet.tracking = msg->tracking;
    packet.id = id_unit8_map.at(msg->id);
    packet.armors_num = msg->armors_num;
    packet.x = msg->position.x;
    packet.y = msg->position.y;
    packet.z = msg->position.z;
    packet.yaw = msg->yaw;
    packet.vx = msg->velocity.x;
    packet.vy = msg->velocity.y;
    packet.vz = msg->velocity.z;
    packet.v_yaw = msg->v_yaw;
    packet.r1 = msg->radius_1;
    packet.r2 = msg->radius_2;
    packet.dz = msg->dz;
    ext_crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

    std::vector<uint8_t> data = toVector(packet);

    down_serial_driver_->port()->send(data);

    // LOG [Send] packet.tracking
    // RCLCPP_INFO(get_logger(), "[Send] packet.tracking %d!", packet.tracking);

    std_msgs::msg::Float64 latency;
    latency.data = (this->now() - msg->header.stamp).seconds() * 1000.0;
    RCLCPP_DEBUG_STREAM(get_logger(), "Total latency: " + std::to_string(latency.data) + "ms");
    latency_pub_->publish(latency);
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
    reopenDownPort();
  }
}

void RMSerialDriver::getParams()
{
  using FlowControl = drivers::serial_driver::FlowControl;
  using Parity = drivers::serial_driver::Parity;
  using StopBits = drivers::serial_driver::StopBits;

  uint32_t up_baud_rate{};
  uint32_t down_baud_rate{};
  auto fc = FlowControl::NONE;
  auto pt = Parity::NONE;
  auto sb = StopBits::ONE;

  try {
    up_device_name_ = declare_parameter<std::string>("up_device_name", "");
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The up device name provided was invalid");
    throw ex;
  }

  try {
    down_device_name_ = declare_parameter<std::string>("down_device_name", "");
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The down device name provided was invalid");
    throw ex;
  }

  try {
    up_baud_rate = declare_parameter<int>("up_baud_rate", 0);
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The up baud_rate provided was invalid");
    throw ex;
  }

  try {
    down_baud_rate = declare_parameter<int>("down_baud_rate", 0);
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The down baud_rate provided was invalid");
    throw ex;
  }

  try {
    const auto fc_string = declare_parameter<std::string>("flow_control", "");

    if (fc_string == "none") {
      fc = FlowControl::NONE;
    } else if (fc_string == "hardware") {
      fc = FlowControl::HARDWARE;
    } else if (fc_string == "software") {
      fc = FlowControl::SOFTWARE;
    } else {
      throw std::invalid_argument{
        "The flow_control parameter must be one of: none, software, or hardware."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The flow_control provided was invalid");
    throw ex;
  }

  try {
    const auto pt_string = declare_parameter<std::string>("parity", "");

    if (pt_string == "none") {
      pt = Parity::NONE;
    } else if (pt_string == "odd") {
      pt = Parity::ODD;
    } else if (pt_string == "even") {
      pt = Parity::EVEN;
    } else {
      throw std::invalid_argument{"The parity parameter must be one of: none, odd, or even."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The parity provided was invalid");
    throw ex;
  }

  try {
    const auto sb_string = declare_parameter<std::string>("stop_bits", "");

    if (sb_string == "1" || sb_string == "1.0") {
      sb = StopBits::ONE;
    } else if (sb_string == "1.5") {
      sb = StopBits::ONE_POINT_FIVE;
    } else if (sb_string == "2" || sb_string == "2.0") {
      sb = StopBits::TWO;
    } else {
      throw std::invalid_argument{"The stop_bits parameter must be one of: 1, 1.5, or 2."};
    }
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The stop_bits provided was invalid");
    throw ex;
  }

  up_device_config_ =
    std::make_unique<drivers::serial_driver::SerialPortConfig>(up_baud_rate, fc, pt, sb);
  down_device_config_ =
    std::make_unique<drivers::serial_driver::SerialPortConfig>(down_baud_rate, fc, pt, sb);
}

void RMSerialDriver::reopenUpPort()
{
  RCLCPP_WARN(get_logger(), "Attempting to reopen up port");
  try {
    if (up_serial_driver_->port()->is_open()) {
      up_serial_driver_->port()->close();
    }
    up_serial_driver_->port()->open();
    RCLCPP_INFO(get_logger(), "Successfully reopened up port");
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while reopening up port: %s", ex.what());
    if (rclcpp::ok()) {
      rclcpp::sleep_for(std::chrono::seconds(1));
      reopenUpPort();
    }
  }
}

void RMSerialDriver::reopenDownPort()
{
  RCLCPP_WARN(get_logger(), "Attempting to reopen down port");
  try {
    if (down_serial_driver_->port()->is_open()) {
      down_serial_driver_->port()->close();
    }
    down_serial_driver_->port()->open();
    RCLCPP_INFO(get_logger(), "Successfully reopened down port");
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while reopening down port: %s", ex.what());
    if (rclcpp::ok()) {
      rclcpp::sleep_for(std::chrono::seconds(1));
      reopenDownPort();
    }
  }
}

void RMSerialDriver::setParam(const rclcpp::Parameter & param)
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

void RMSerialDriver::resetTracker()
{
  if (!reset_tracker_client_->service_is_ready()) {
    RCLCPP_WARN(get_logger(), "Service not ready, skipping tracker reset");
    return;
  }

  auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
  reset_tracker_client_->async_send_request(request);
  RCLCPP_INFO(get_logger(), "Reset tracker!");
}

}  // namespace rm_serial_driver

#include "rclcpp_components/register_node_macro.hpp"

// Register the component with class_loader.
// This acts as a sort of entry point, allowing the component to be discoverable when its library
// is being loaded into a running process.
RCLCPP_COMPONENTS_REGISTER_NODE(ext_serial_driver::RMSerialDriver)
