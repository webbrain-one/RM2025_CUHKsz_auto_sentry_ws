#include "rm_serial_ext/rm_serial_ext_down.hpp"

namespace ext_serial_driver
{
    DOWNSerialDriver::DOWNSerialDriver(const rclcpp::NodeOptions &options)
        : Node("rm_serial_ext_down", options)
    {
        port_ = std::make_unique<Port>(2);
        RCLCPP_INFO(get_logger(), "Start DOWNSerialDriver!");

        port_->getParams("/dev/down_serial", 115200, "none", "none", "1");

        // Create Publisher
        rc_msg_pub_ =
            this->create_publisher<rm_decision_interfaces::msg::TestMsg>("/test_msg", 10);
        latency_pub_ = this->create_publisher<std_msgs::msg::Float64>("/latency", 10);
        marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("/aiming_point", 10);
        // TF broadcaster
        timestamp_offset_ = this->declare_parameter("timestamp_offset", 0.0);
        tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
        // Detect parameter client
        detector_param_client_ = std::make_shared<rclcpp::AsyncParametersClient>(this, "armor_detector");
        // Tracker reset service client
        reset_tracker_client_ = this->create_client<std_srvs::srv::Trigger>("/tracker/reset");

        try
        {
            port_->serial_driver_->init_port(port_->device_name_, *port_->device_config_);
            if (!port_->serial_driver_->port()->is_open())
            {
                port_->serial_driver_->port()->open();
                port_->receive_thread_ = std::thread(&DOWNSerialDriver::receiveData, this);
                // LOG
                RCLCPP_INFO(get_logger(), "serial open OK!");
            }
        }
        catch (const std::exception &ex)
        {
            RCLCPP_ERROR(
                get_logger(), "Error creating serial port: %s - %s", port_->device_name_.c_str(), ex.what());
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
    }

    void DOWNSerialDriver::receiveData()
    {
        std::vector<uint8_t> header(1);
        std::vector<uint8_t> data;
        data.reserve(sizeof(DownReceivePacket));

        while (rclcpp::ok())
        {
            try
            {
                port_->serial_driver_->port()->receive(header);

                if (header[0] == 0x5A)
                {
                    data.resize(sizeof(DownReceivePacket) - 1);
                    port_->serial_driver_->port()->receive(data);

                    data.insert(data.begin(), header[0]);
                    DownReceivePacket packet = fromDownVector(data);

                    bool crc_ok =
                        crc16::Verify_CRC16_Check_Sum(reinterpret_cast<const uint8_t *>(&packet), sizeof(packet));

                    if (crc_ok)
                    {

                        RCLCPP_INFO(get_logger(), "CRC OK!");
                        // receive RC
                        test_msg_.linear_vx = packet.linear_vx;
                        test_msg_.linear_vy = packet.linear_vy;
                        test_msg_.linear_vw = packet.linear_vw;
                        test_msg_.mode = packet.mode;
                        rc_msg_pub_->publish(test_msg_);

                        if (!initial_set_param_ || packet.detect_color != previous_receive_color_)
                        {
                            setParam(rclcpp::Parameter("detect_color", packet.detect_color));
                            previous_receive_color_ = packet.detect_color;
                        }
                        if (packet.reset_tracker)
                        {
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

                        if (abs(packet.aim_x) > 0.01)
                        {
                            aiming_point_.header.stamp = this->now();
                            aiming_point_.pose.position.x = packet.aim_x;
                            aiming_point_.pose.position.y = packet.aim_y;
                            aiming_point_.pose.position.z = packet.aim_z;
                            marker_pub_->publish(aiming_point_);
                        }
                    }
                    else
                    {
                        RCLCPP_ERROR(get_logger(), "CRC error!");
                    }
                }
                else
                {
                    RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 20, "Invalid header: %02X", header[0]);
                }
            }
            catch (const std::exception &ex)
            {
                RCLCPP_ERROR_THROTTLE(
                    get_logger(), *get_clock(), 20, "Error while receiving data: %s", ex.what());
                port_->reopenPort();
            }
        }
    }
    void DOWNSerialDriver::setParam(const rclcpp::Parameter &param)
    {
        if (!detector_param_client_->service_is_ready())
        {
            RCLCPP_WARN(get_logger(), "Service not ready, skipping parameter set");
            return;
        }
        if (!set_param_future_.valid() || set_param_future_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
        {
            RCLCPP_INFO(get_logger(), "Setting detect_color to %ld...", param.as_int());
            set_param_future_ = detector_param_client_->set_parameters(
                {param}, [this, param](const ResultFuturePtr &results)
                {
                    for (const auto & result : results.get()) {
                        if (!result.successful) {
                            RCLCPP_ERROR(get_logger(), "Failed to set parameter: %s", result.reason.c_str());
                            return;
                        }
                    }
                RCLCPP_INFO(get_logger(), "Successfully set detect_color to %ld!", param.as_int());
                initial_set_param_ = true; });
        }
    }
    void DOWNSerialDriver::resetTracker()
    {
        if (!reset_tracker_client_->service_is_ready())
        {
            RCLCPP_WARN(get_logger(), "Service not ready, skipping tracker reset");
            return;
        }

        auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
        reset_tracker_client_->async_send_request(request);
        RCLCPP_INFO(get_logger(), "Reset tracker!");
    }
}

#include "rclcpp_components/register_node_macro.hpp"

// Register the component with class_loader.
// This acts as a sort of entry point, allowing the component to be discoverable when its library
// is being loaded into a running process.
RCLCPP_COMPONENTS_REGISTER_NODE(ext_serial_driver::DOWNSerialDriver)