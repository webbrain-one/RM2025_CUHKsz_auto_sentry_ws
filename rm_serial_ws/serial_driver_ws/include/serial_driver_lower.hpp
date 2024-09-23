#ifndef SERIAL_DRIVER_LOWER_HPP
#define SERIAL_DRIVER_LOWER_HPP

// 新加的，serial_driver_base是基类，upper和lower都是它的衍生类。
// upper和lower都需要的头文件，已经在serial_driver_base当中被include了。
#include "serial_driver_base.hpp"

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

namespace serial_driver_lower{
    
class SerialDriverLower : public  SerialDriverBase {
public:
// constructor, destructor

  explicit SerialDriverLower(const rclcpp::NodeOptions & options);

  ~SerialDriverLower() override;

private: 

  // same function name, different definition in upper and lower
  
  void receiveData();

  void sendData(const rm_decision_interfaces::msg::TestMsg::SharedPtr msg);

  // function name only in upper

  void setParam(const rclcpp::Parameter & param);

  void resetTracker();

// only in upper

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

  rclcpp::Subscription<rm_decision_interfaces::msg::TestMsg>::SharedPtr test_msg_sub_;

  // upper for debug usage
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr latency_pub_;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;

};
}

#endif