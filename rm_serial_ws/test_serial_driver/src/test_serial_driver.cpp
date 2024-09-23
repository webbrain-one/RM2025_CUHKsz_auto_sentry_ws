// 下位机与NUC通信

// cpp both include ROS2
#include <rclcpp/logging.hpp>
#include <rclcpp/qos.hpp>
#include <rclcpp/utilities.hpp>

// cpp both include rm
// 在合并的包里，可能需要更改路径了？
#include <serial_driver/serial_driver.hpp>
#include "test_serial_driver/crc.hpp"
#include "test_serial_driver/packet.hpp"
#include "test_serial_driver/test_serial_driver.hpp"

// cpp both include C++ system
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

// cpp lower include
#include <sensor_msgs/msg/imu.hpp>

namespace test_serial_driver
{
  {
  // constructor destructpor
RMSerialDriver::RMSerialDriver(const rclcpp::NodeOptions & options)
: Node("test_serial_driver", options),
  owned_ctx_{new IoContext(2)},
  serial_driver_{new drivers::serial_driver::SerialDriver(*owned_ctx_)}
{
  RCLCPP_INFO(get_logger(), "Start TestSerialDriver!");

  getParams();

  // imu_pub_ = this->create_publisher<sensor_msgs::msg::Imu>("imu",10);
  
  all_robot_hp_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::AllRobotHP>("/all_robot_hp", 3);
  robot_status_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::RobotStatus>("/robot_status", 10);
  game_status_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::GameStatus>("/game_status", 1);
  test_msg_pub_ =
    this->create_publisher<rm_decision_interfaces::msg::TestMsg>("/test_msg", 1);
  try {
    serial_driver_->init_port(device_name_, *device_config_);
    if (!serial_driver_->port()->is_open()) {
      serial_driver_->port()->open();
      receive_thread_ = std::thread(&RMSerialDriver::receiveData, this);

      // LOG
      RCLCPP_INFO(get_logger(), "serial open OK!");
    }
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(
      get_logger(), "Error creating serial port: %s - %s", device_name_.c_str(), ex.what());
    throw ex;
  }

  // Create Subscription
  // 这里设置一个回调而不是在 SendData() 中增加一个外层循环，是为了方便后续拓展，因为上位机发送信息给下位机肯定是通过获取话题数据
  // 详细解释：每当新的 sensor_msgs::msg::Imu 消息发布到 /imu 话题时，sendData() 函数会被调用，将消息作为参数传递给它，从而触发数据发送操作。
  // 使用时请注意修改这里~ 将 imu_sub_ 更改为你需要订阅的话题 
  // imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
  //   "/imu", rclcpp::SensorDataQoS(),
  //   std::bind(&RMSerialDriver::sendData, this, std::placeholders::_1));
  
  cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
    "/cmd_vel", 100,
    std::bind(&RMSerialDriver::sendData, this, std::placeholders::_1));
}

RMSerialDriver::~RMSerialDriver()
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

// 上位机下位机都有的函数名，且定义完全相同。
void RMSerialDriver::getParams()
{
  using FlowControl = drivers::serial_driver::FlowControl;
  using Parity = drivers::serial_driver::Parity;
  using StopBits = drivers::serial_driver::StopBits;

  uint32_t baud_rate{};
  auto fc = FlowControl::NONE;
  auto pt = Parity::NONE;
  auto sb = StopBits::ONE;

  try {
    device_name_ = declare_parameter<std::string>("device_name", "");
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The device name provided was invalid");
    throw ex;
  }

  try {
    baud_rate = declare_parameter<int>("baud_rate", 0);
  } catch (rclcpp::ParameterTypeException & ex) {
    RCLCPP_ERROR(get_logger(), "The baud_rate provided was invalid");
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

  device_config_ =
    std::make_unique<drivers::serial_driver::SerialPortConfig>(baud_rate, fc, pt, sb);
}

void RMSerialDriver::reopenPort()
{
  RCLCPP_WARN(get_logger(), "Attempting to reopen port");
  try {
    if (serial_driver_->port()->is_open()) {
      serial_driver_->port()->close();
    }
    serial_driver_->port()->open();
    RCLCPP_INFO(get_logger(), "Successfully reopened port");
  } catch (const std::exception & ex) {
    RCLCPP_ERROR(get_logger(), "Error while reopening port: %s", ex.what());
    if (rclcpp::ok()) {
      rclcpp::sleep_for(std::chrono::seconds(1));
      reopenPort();
    }
  }
}


// 上位机下位机都有的函数名，但是定义不同。这里是下位机。

void RMSerialDriver::receiveData()
{
  std::vector<uint8_t> header(1); //unsigned int (16)
  std::vector<uint8_t> data;
  data.reserve(sizeof(ReceivePacket));

  while (rclcpp::ok()) {


    try {
      serial_driver_->port()->receive(header);

      if (header[0] == 0x22) {

        data.resize(sizeof(ReceivePacket) - 1);
        serial_driver_->port()->receive(data);

          RCLCPP_INFO(get_logger(), "[Receive] Quaternion01 %u!", packet.game_progress);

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

// receive test msg
          test_msg_.is_stop = packet.is_stop;
          test_msg_.is_shoot = packet.is_shoot;
          test_msg_.is_control = packet.is_control;

          test_msg_pub_->publish(test_msg_);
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

void RMSerialDriver::sendData(const geometry_msgs::msg::Twist msg)
{
  // while (rclcpp::ok()) {
    try {
      SendPacket packet;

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

      test_crc16::Append_CRC16_Check_Sum(reinterpret_cast<uint8_t *>(&packet), sizeof(packet));

      std::vector<uint8_t> data = toVector(packet);

      serial_driver_->port()->send(data);

    } catch (const std::exception & ex) {
      RCLCPP_ERROR(get_logger(), "Error while sending data: %s", ex.what());
      reopenPort();
    }
  // }
}



}// namespace test_serial_driver

//下位机include
#include "rclcpp_components/register_node_macro.hpp"

// Register the component with class_loader.
// This acts as a sort of entry point, allowing the component to be discoverable when its library
// is being loaded into a running process.
RCLCPP_COMPONENTS_REGISTER_NODE(test_serial_driver::RMSerialDriver)
