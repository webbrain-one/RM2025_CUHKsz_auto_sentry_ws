// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rm_decision_interfaces/msg/detail/robot_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rm_decision_interfaces
{

namespace msg
{

namespace builder
{

class Init_RobotStatus_is_attacked
{
public:
  explicit Init_RobotStatus_is_attacked(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  ::rm_decision_interfaces::msg::RobotStatus is_attacked(::rm_decision_interfaces::msg::RobotStatus::_is_attacked_type arg)
  {
    msg_.is_attacked = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_team_color
{
public:
  explicit Init_RobotStatus_team_color(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_is_attacked team_color(::rm_decision_interfaces::msg::RobotStatus::_team_color_type arg)
  {
    msg_.team_color = std::move(arg);
    return Init_RobotStatus_is_attacked(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_angle
{
public:
  explicit Init_RobotStatus_angle(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_team_color angle(::rm_decision_interfaces::msg::RobotStatus::_angle_type arg)
  {
    msg_.angle = std::move(arg);
    return Init_RobotStatus_team_color(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_y
{
public:
  explicit Init_RobotStatus_y(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_angle y(::rm_decision_interfaces::msg::RobotStatus::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_RobotStatus_angle(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_x
{
public:
  explicit Init_RobotStatus_x(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_y x(::rm_decision_interfaces::msg::RobotStatus::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_RobotStatus_y(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_shooter_17mm_1_barrel_heat
{
public:
  explicit Init_RobotStatus_shooter_17mm_1_barrel_heat(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_x shooter_17mm_1_barrel_heat(::rm_decision_interfaces::msg::RobotStatus::_shooter_17mm_1_barrel_heat_type arg)
  {
    msg_.shooter_17mm_1_barrel_heat = std::move(arg);
    return Init_RobotStatus_x(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_shooter_barre1_heat_limit
{
public:
  explicit Init_RobotStatus_shooter_barre1_heat_limit(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_shooter_17mm_1_barrel_heat shooter_barre1_heat_limit(::rm_decision_interfaces::msg::RobotStatus::_shooter_barre1_heat_limit_type arg)
  {
    msg_.shooter_barre1_heat_limit = std::move(arg);
    return Init_RobotStatus_shooter_17mm_1_barrel_heat(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_chassis_power_limit
{
public:
  explicit Init_RobotStatus_chassis_power_limit(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_shooter_barre1_heat_limit chassis_power_limit(::rm_decision_interfaces::msg::RobotStatus::_chassis_power_limit_type arg)
  {
    msg_.chassis_power_limit = std::move(arg);
    return Init_RobotStatus_shooter_barre1_heat_limit(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_chassis_power
{
public:
  explicit Init_RobotStatus_chassis_power(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_chassis_power_limit chassis_power(::rm_decision_interfaces::msg::RobotStatus::_chassis_power_type arg)
  {
    msg_.chassis_power = std::move(arg);
    return Init_RobotStatus_chassis_power_limit(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_current_hp
{
public:
  explicit Init_RobotStatus_current_hp(::rm_decision_interfaces::msg::RobotStatus & msg)
  : msg_(msg)
  {}
  Init_RobotStatus_chassis_power current_hp(::rm_decision_interfaces::msg::RobotStatus::_current_hp_type arg)
  {
    msg_.current_hp = std::move(arg);
    return Init_RobotStatus_chassis_power(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

class Init_RobotStatus_robot_id
{
public:
  Init_RobotStatus_robot_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RobotStatus_current_hp robot_id(::rm_decision_interfaces::msg::RobotStatus::_robot_id_type arg)
  {
    msg_.robot_id = std::move(arg);
    return Init_RobotStatus_current_hp(msg_);
  }

private:
  ::rm_decision_interfaces::msg::RobotStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rm_decision_interfaces::msg::RobotStatus>()
{
  return rm_decision_interfaces::msg::builder::Init_RobotStatus_robot_id();
}

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__BUILDER_HPP_
