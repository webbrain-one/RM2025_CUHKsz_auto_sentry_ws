// 下位机与NUC通信

#ifndef TEST_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
#define TEST_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

// hpp both include ROS2
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <rclcpp/publisher.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/subscription.hpp>
#include <serial_driver/serial_driver.hpp>
#include <std_msgs/msg/float64.hpp>
#include <std_srvs/srv/trigger.hpp>

// hpp both include C++ system
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

// hpp lower include ROS2
#include <geometry_msgs/msg/twist.hpp>
#include <rm_decision_interfaces/msg/all_robot_hp.hpp>

// hpp lower include rm
#include <rm_decision_interfaces/msg/detail/all_robot_hp__struct.hpp>
#include <rm_decision_interfaces/msg/detail/game_status__struct.hpp>
#include <rm_decision_interfaces/msg/detail/robot_status__struct.hpp>
#include <rm_decision_interfaces/msg/detail/test_msg__struct.hpp>
#include <rm_decision_interfaces/msg/game_status.hpp>
#include <rm_decision_interfaces/msg/robot_status.hpp>
#include <rm_decision_interfaces/msg/test_msg.hpp>

namespace test_serial_driver
{
class RMSerialDriver : public rclcpp::Node
{
public:
  
  // constructor, destructor
  
  explicit RMSerialDriver(const rclcpp::NodeOptions & options);

  ~RMSerialDriver() override;

private:
  
  // exactly same definition in upper and lower

  void reopenPort();

  void getParams();

  // same function name, different definition in upper and lower

  void receiveData();

  void sendData(const geometry_msgs::msg::Twist msg);

// both 

  // Serial port
  std::unique_ptr<IoContext> owned_ctx_;
  std::string device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> serial_driver_;

  std::thread receive_thread_;

// only in lower 

 rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;

  // Transmit referee system
  rclcpp::Publisher<rm_decision_interfaces::msg::AllRobotHP>::SharedPtr all_robot_hp_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::GameStatus>::SharedPtr game_status_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::TestMsg>::SharedPtr test_msg_pub_;
  
  // Receive packet (Referee system)
  rm_decision_interfaces::msg::AllRobotHP all_robot_hp_;
  rm_decision_interfaces::msg::RobotStatus robot_status_;
  rm_decision_interfaces::msg::GameStatus game_status_;
  rm_decision_interfaces::msg::TestMsg test_msg_;


};
}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
