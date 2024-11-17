#include "rm_behavior_tree/plugins/action/retreat_action.hpp"

namespace rm_behavior_tree
{

RetreatAction::RetreatAction(
    const std::string & name, 
    const BT::NodeConfig & conf, 
    const BT::RosNodeParams & params)
: BT::RosActionNode<nav2_msgs::action::NavigateToPose>(name, conf, params)
{
    // publisher_goal_pose = this->create_publisher<geometry_msgs::msg::PoseStamped>("goal_pose", 10);
}

bool RetreatAction::setGoal(Goal & goal)
{
    // 从输入端口获取 RobotStatus 消息
    auto msg = getInput<rm_decision_interfaces::msg::RobotStatus>("message");
    if (!msg) {
        RCLCPP_WARN(node_->get_logger(), "Missing required input [message]");
        return false;
    }

    // 获取队伍颜色
    team_color_ = msg->team_color;

    // 根据队伍颜色设置目标位置
    geometry_msgs::msg::PoseStamped target_pose;
    target_pose.header.frame_id = "map";
    target_pose.header.stamp = node_->now();

    if (team_color_ == 0) {
        target_pose.pose.position.x = 0.0;
        target_pose.pose.position.y = 0.0;
        target_pose.pose.position.z = 0.0;
        target_pose.pose.orientation.x = 0.0;
        target_pose.pose.orientation.y = 0.0;
        target_pose.pose.orientation.z = 0.0;
    } else if (team_color_ == 1) {
        target_pose.pose.position.x = 12.0;
        target_pose.pose.position.y = 8.0;
        target_pose.pose.position.y = 0.0;
        target_pose.pose.position.z = 0.0;
        target_pose.pose.orientation.x = 0.0;
        target_pose.pose.orientation.y = 0.0;
        target_pose.pose.orientation.z = 0.0;
    } else {
        RCLCPP_WARN(node_->get_logger(), "Invalid team color in RobotStatus message.");
        return false;
    }

    target_pose.pose.orientation.w = 1.0; // 设置默认朝向
    goal.pose = target_pose;

    std::cout << "Goal_pose: [ "
    << std::fixed << std::setprecision(1)
    << goal.pose.pose.position.x << ", "
    << goal.pose.pose.position.y << ", "
    << goal.pose.pose.position.z << ", "
    << goal.pose.pose.orientation.x << ", "
    << goal.pose.pose.orientation.y << ", "
    << goal.pose.pose.orientation.z << ", "
    << goal.pose.pose.orientation.w << " ]\n";

    // publisher_goal_pose->publish(target_pose);

    return true;
}

void RetreatAction::onHalt()
{
    RCLCPP_INFO(node_->get_logger(), "RetreatAction halted.");
}

BT::NodeStatus RetreatAction::onResultReceived(const WrappedResult & wr)
{
    switch (wr.code) {
        case rclcpp_action::ResultCode::SUCCEEDED:
            RCLCPP_INFO(node_->get_logger(), "Retreat goal succeeded!");
            return BT::NodeStatus::SUCCESS;

        case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_WARN(node_->get_logger(), "Retreat goal was aborted");
            return BT::NodeStatus::FAILURE;

        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_WARN(node_->get_logger(), "Retreat goal was canceled");
            return BT::NodeStatus::FAILURE;

        default:
            RCLCPP_ERROR(node_->get_logger(), "Unknown result code for retreat goal");
            return BT::NodeStatus::FAILURE;
    }
}

BT::NodeStatus RetreatAction::onFeedback(
    const std::shared_ptr<const nav2_msgs::action::NavigateToPose::Feedback> feedback)
{
    // 输出反馈信息，显示距离剩余
    if (feedback) {
        RCLCPP_INFO(node_->get_logger(), "Distance remaining to retreat target: %.2f", feedback->distance_remaining);
    }
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus RetreatAction::onFailure(BT::ActionNodeErrorCode error)
{
    RCLCPP_ERROR(node_->get_logger(), "RetreatAction failed with error code: %d", static_cast<int>(error));
    return BT::NodeStatus::FAILURE;
}

} // namespace rm_behavior_tree

#include "behaviortree_cpp/bt_factory.h"
BT_REGISTER_NODES(factory)
{
    factory.registerNodeType<rm_behavior_tree::RetreatAction>("RetreatAction");
}
