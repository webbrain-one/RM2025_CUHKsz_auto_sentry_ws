#include "rm_behavior_tree/plugins/condition/is_center_occupied.hpp"

namespace rm_behavior_tree
{

IsCenterOccupiedCondition::IsCenterOccupiedCondition(const std::string & name, const BT::NodeConfig & config)
: BT::SimpleConditionNode(name, std::bind(&IsCenterOccupiedCondition::checkCenterOccupied, this), config)
{
}

BT::NodeStatus IsCenterOccupiedCondition::checkCenterOccupied()
{
  auto msg = getInput<rm_decision_interfaces::msg::GameStatus>("message");
  if (!msg) {
    // std::cout << "missing required input [game_status]" << '\n';
    return BT::NodeStatus::FAILURE;
  }

  if (msg->event_data == 2 && msg->game_progress == 3) {
    return BT::NodeStatus::SUCCESS;
  } else {
    return BT::NodeStatus::FAILURE;
  }
}
}  // namespace rm_behavior_tree

#include "behaviortree_cpp/bt_factory.h"
BT_REGISTER_NODES(factory)
{
  factory.registerNodeType<rm_behavior_tree::IsCenterOccupiedCondition>("IsCenterOccupied");
}
