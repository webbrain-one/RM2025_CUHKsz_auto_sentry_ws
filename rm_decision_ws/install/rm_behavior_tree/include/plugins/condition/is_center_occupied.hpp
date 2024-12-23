#ifndef RM_BEHAVIOR_TREE__PLUGINS__ACTION__IS_CENTER_OCCUPIED_HPP_
#define RM_BEHAVIOR_TREE__PLUGINS__ACTION__IS_CENTER_OCCUPIED_HPP_

#include "behaviortree_cpp/condition_node.h"
#include "rm_decision_interfaces/msg/game_status.hpp"

namespace rm_behavior_tree
{

/**
 * @brief condition节点，用于判断中心增益点是否被敌方占领
  *
 * @param[in] message 比赛状态话题id
 * 
 */
class IsCenterOccupiedCondition : public BT::SimpleConditionNode
{
public:
  IsCenterOccupiedCondition(const std::string & name, const BT::NodeConfig & config);

  BT::NodeStatus checkCenterOccupied();

  static BT::PortsList providedPorts()
  {
    return {
      BT::InputPort<rm_decision_interfaces::msg::GameStatus>("message"),
    };
  }
};
}  // namespace rm_behavior_tree

#endif  // RM_BEHAVIOR_TREE__PLUGINS__ACTION__IS_CENTER_OCCUPIED_HPP_