#ifndef SERIAL_DRIVER_UPPER_HPP
#define SERIAL_DRIVER_UPPER_HPP

// 新加的，serial_driver_base是基类，upper和lower都是它的衍生类。
#include "serial_driver_base.hpp"

// hpp upper include ROS2
#include <tf2_ros/transform_broadcaster.h>

// hpp upper include rm
#include "auto_aim_interfaces/msg/target.hpp"
#include <rm_decision_interfaces/msg/test_msg.hpp>

namespace serial_driver_upper{
class SerialDriverUpper : public  SerialDriverBase {

public: 
  // constructor, destructor

  explicit SerialDriverUpper(const rclcpp::NodeOptions & options);

  ~SerialDriverUpper() override;

private: 
// same function name, different definition in upper and lower
  
  void receiveData();

  void sendData(const rm_decision_interfaces::msg::TestMsg::SharedPtr msg);

  // function name only in upper

  void setParam(const rclcpp::Parameter & param);

  void resetTracker();
};

    
}

#endif