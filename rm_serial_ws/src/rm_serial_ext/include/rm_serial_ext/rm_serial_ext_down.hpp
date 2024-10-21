#ifndef DOWN_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_
#define DOWN_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_

#include "rm_serial_ext/crc.hpp"
#include "rm_serial_ext/packet.hpp"
#include "rm_serial_ext/serial_driver.hpp"
// ros2
#include <rclcpp/publisher.hpp>
#include <rclcpp/subscription.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <std_msgs/msg/float64.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <auto_aim_interfaces/msg/target.hpp>
#include <rm_decision_interfaces/msg/test_msg.hpp>

namespace ext_serial_driver
{
    class DOWNSerialDriver : public rclcpp::Node
    {
    public:
        explicit DOWNSerialDriver(const rclcpp::NodeOptions &options);

    private:
        void receiveData();
        void setParam(const rclcpp::Parameter &param);
        void resetTracker();

        // Serial port
        std::unique_ptr<Port> port_;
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
        // Transmit referee system
        rclcpp::Publisher<rm_decision_interfaces::msg::TestMsg>::SharedPtr rc_msg_pub_;
        rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr latency_pub_;
        rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub_;
        // Send and Receive packet (Referee system)
        rm_decision_interfaces::msg::TestMsg test_msg_;
    };
}

#endif // DOWN_SERIAL_DRIVER__RM_SERIAL_DRIVER_HPP_