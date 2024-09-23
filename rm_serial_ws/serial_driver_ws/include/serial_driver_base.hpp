#ifndef SERIAL_DRIVER_BASE_HPP
#define SERIAL_DRIVER_BASE_HPP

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

namespace serial_driver_base{

class SerialDriverBase :  public rclcpp::Node
{

public: 
  // constructor, destructor
  
  explicit SerialDriverBase(const rclcpp::NodeOptions & options);

  ~SerialDriverBase() override;

protected:
  // exactly same definition in upper and lower

  void reopenPort();

  void getParams();

  // both 

  // Serial port
  std::unique_ptr<IoContext> owned_ctx_;
  std::string device_name_;
  std::unique_ptr<drivers::serial_driver::SerialPortConfig> device_config_;
  std::unique_ptr<drivers::serial_driver::SerialDriver> serial_driver_;

  std::thread receive_thread_;
};

}

#endif