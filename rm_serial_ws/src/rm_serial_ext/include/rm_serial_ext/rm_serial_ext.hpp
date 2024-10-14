#ifndef EXT_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
#define EXT_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

#include <tf2_ros/transform_broadcaster.h>

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <rclcpp/publisher.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/subscription.hpp>
#include <rm_decision_interfaces/msg/all_robot_hp.hpp>
#include <rm_decision_interfaces/msg/detail/all_robot_hp__struct.hpp>
#include <rm_decision_interfaces/msg/detail/game_status__struct.hpp>
#include <rm_decision_interfaces/msg/detail/robot_status__struct.hpp>
#include <rm_decision_interfaces/msg/game_status.hpp>
#include <rm_decision_interfaces/msg/robot_status.hpp>
#include <serial_driver/serial_driver.hpp>
#include <std_msgs/msg/float64.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <visualization_msgs/msg/marker.hpp>

// C++ system
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <mutex>
#include <vector>

#include "auto_aim_interfaces/msg/target.hpp"
#include <rm_decision_interfaces/msg/test_msg.hpp>

namespace ext_serial_driver
{
class RMSerialDriver : public rclcpp::Node
{
public:
  explicit RMSerialDriver(const rclcpp::NodeOptions & options);

  ~RMSerialDriver() override;

private:
  void getParams();

  void receiveUpData();
  void receiveDownData();

  // void sendNavData(const geometry_msgs::msg::Twist msg);
  void sendNavData();
  void sendRCData();
  void sendData(auto_aim_interfaces::msg::Target::SharedPtr msg);

  void reopenUpPort();

  void reopenDownPort();

  void setParam(const rclcpp::Parameter & param);

  void resetTracker();

  // Serial port
  std::unique_ptr<IoContext> owned_ctx_;
  // up_device
  std::string up_device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> up_device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> up_serial_driver_;
  //down_device
  std::string down_device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> down_device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> down_serial_driver_;

  // rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_pub_;
  // rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
  rclcpp::Subscription<rm_decision_interfaces::msg::TestMsg>::SharedPtr rc_vel_sub_;

  // Transmit referee system
  rclcpp::Publisher<rm_decision_interfaces::msg::AllRobotHP>::SharedPtr all_robot_hp_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr robot_status_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::GameStatus>::SharedPtr game_status_pub_;
  rclcpp::Publisher<rm_decision_interfaces::msg::TestMsg>::SharedPtr rc_msg_pub_;
  rclcpp::TimerBase::SharedPtr timer_transmit;
  
  // Receive packet (Referee system)
  rm_decision_interfaces::msg::AllRobotHP all_robot_hp_;
  rm_decision_interfaces::msg::RobotStatus robot_status_;
  rm_decision_interfaces::msg::GameStatus game_status_;
  rm_decision_interfaces::msg::TestMsg rc_msg_;

  // down
  // Param client to set detect_colr
  using ResultFuturePtr = std::shared_future<std::vector<rcl_interfaces::msg::SetParametersResult>>;
  bool initial_set_param_ = false;
  uint8_t previous_receive_color_ = 0;
  rclcpp::AsyncParametersClient::SharedPtr detector_param_client_;
  ResultFuturePtr set_param_future_;

  // Service client to reset tracker
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr reset_tracker_client_;

  // Aimimg point receiving from serial port for visualization
  visualization_msgs::msg::Marker aiming_point_;

  // Broadcast tf from odom to gimbal_link
  double timestamp_offset_ = 0;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;

  rclcpp::Subscription<auto_aim_interfaces::msg::Target>::SharedPtr target_sub_;

  // For debug usage
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr latency_pub_;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;

  std::thread up_receive_thread_;
  std::thread down_receive_thread_;

  std::mutex transmit_mutex;
};
}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
