// Copyright (c) 2022 ChenJun
// Licensed under the Apache-2.0 License.

// 上C板与NUC通信

#ifndef TXT_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
#define TXT_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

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

// hpp upper include ROS2
#include <tf2_ros/transform_broadcaster.h>

// hpp upper include rm
#include "auto_aim_interfaces/msg/target.hpp"
#include <rm_decision_interfaces/msg/test_msg.hpp>

namespace txt_serial_driver
{
class RMSerialDriver : public rclcpp::Node
{
public:

  // constructor, destructor

  explicit RMSerialDriver(const rclcpp::NodeOptions & options);

  ~RMSerialDriver() override;

private:

    // exactly same definition in upper and lower

  void getParams();

  void reopenPort();

  // same function name, different definition in upper and lower
  
  void receiveData();

  void sendData(const rm_decision_interfaces::msg::TestMsg::SharedPtr msg);

  // function name only in upper

  void setParam(const rclcpp::Parameter & param);

  void resetTracker();

// both 
  // Serial port
  std::unique_ptr<IoContext> owned_ctx_;
  std::string device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> serial_driver_;

  std::thread receive_thread_;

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
}  // namespace rm_serial_driver

#endif  // RM_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
