// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rm_decision_interfaces:msg/RobotStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_
#define RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__rm_decision_interfaces__msg__RobotStatus __attribute__((deprecated))
#else
# define DEPRECATED__rm_decision_interfaces__msg__RobotStatus __declspec(deprecated)
#endif

namespace rm_decision_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct RobotStatus_
{
  using Type = RobotStatus_<ContainerAllocator>;

  explicit RobotStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_id = 0;
      this->current_hp = 0;
      this->chassis_power = 0.0;
      this->chassis_power_limit = 0;
      this->shooter_barre1_heat_limit = 0;
      this->shooter_17mm_1_barrel_heat = 0;
      this->x = 0.0;
      this->y = 0.0;
      this->angle = 0.0;
      this->team_color = false;
      this->is_attacked = false;
    }
  }

  explicit RobotStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_id = 0;
      this->current_hp = 0;
      this->chassis_power = 0.0;
      this->chassis_power_limit = 0;
      this->shooter_barre1_heat_limit = 0;
      this->shooter_17mm_1_barrel_heat = 0;
      this->x = 0.0;
      this->y = 0.0;
      this->angle = 0.0;
      this->team_color = false;
      this->is_attacked = false;
    }
  }

  // field types and members
  using _robot_id_type =
    uint8_t;
  _robot_id_type robot_id;
  using _current_hp_type =
    uint16_t;
  _current_hp_type current_hp;
  using _chassis_power_type =
    double;
  _chassis_power_type chassis_power;
  using _chassis_power_limit_type =
    uint16_t;
  _chassis_power_limit_type chassis_power_limit;
  using _shooter_barre1_heat_limit_type =
    uint16_t;
  _shooter_barre1_heat_limit_type shooter_barre1_heat_limit;
  using _shooter_17mm_1_barrel_heat_type =
    uint16_t;
  _shooter_17mm_1_barrel_heat_type shooter_17mm_1_barrel_heat;
  using _x_type =
    double;
  _x_type x;
  using _y_type =
    double;
  _y_type y;
  using _angle_type =
    double;
  _angle_type angle;
  using _team_color_type =
    bool;
  _team_color_type team_color;
  using _is_attacked_type =
    bool;
  _is_attacked_type is_attacked;

  // setters for named parameter idiom
  Type & set__robot_id(
    const uint8_t & _arg)
  {
    this->robot_id = _arg;
    return *this;
  }
  Type & set__current_hp(
    const uint16_t & _arg)
  {
    this->current_hp = _arg;
    return *this;
  }
  Type & set__chassis_power(
    const double & _arg)
  {
    this->chassis_power = _arg;
    return *this;
  }
  Type & set__chassis_power_limit(
    const uint16_t & _arg)
  {
    this->chassis_power_limit = _arg;
    return *this;
  }
  Type & set__shooter_barre1_heat_limit(
    const uint16_t & _arg)
  {
    this->shooter_barre1_heat_limit = _arg;
    return *this;
  }
  Type & set__shooter_17mm_1_barrel_heat(
    const uint16_t & _arg)
  {
    this->shooter_17mm_1_barrel_heat = _arg;
    return *this;
  }
  Type & set__x(
    const double & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const double & _arg)
  {
    this->y = _arg;
    return *this;
  }
  Type & set__angle(
    const double & _arg)
  {
    this->angle = _arg;
    return *this;
  }
  Type & set__team_color(
    const bool & _arg)
  {
    this->team_color = _arg;
    return *this;
  }
  Type & set__is_attacked(
    const bool & _arg)
  {
    this->is_attacked = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rm_decision_interfaces__msg__RobotStatus
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rm_decision_interfaces__msg__RobotStatus
    std::shared_ptr<rm_decision_interfaces::msg::RobotStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const RobotStatus_ & other) const
  {
    if (this->robot_id != other.robot_id) {
      return false;
    }
    if (this->current_hp != other.current_hp) {
      return false;
    }
    if (this->chassis_power != other.chassis_power) {
      return false;
    }
    if (this->chassis_power_limit != other.chassis_power_limit) {
      return false;
    }
    if (this->shooter_barre1_heat_limit != other.shooter_barre1_heat_limit) {
      return false;
    }
    if (this->shooter_17mm_1_barrel_heat != other.shooter_17mm_1_barrel_heat) {
      return false;
    }
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    if (this->angle != other.angle) {
      return false;
    }
    if (this->team_color != other.team_color) {
      return false;
    }
    if (this->is_attacked != other.is_attacked) {
      return false;
    }
    return true;
  }
  bool operator!=(const RobotStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct RobotStatus_

// alias to use template instance with default allocator
using RobotStatus =
  rm_decision_interfaces::msg::RobotStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rm_decision_interfaces

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__ROBOT_STATUS__STRUCT_HPP_
