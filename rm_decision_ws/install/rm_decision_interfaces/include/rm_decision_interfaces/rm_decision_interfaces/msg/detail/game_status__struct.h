// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rm_decision_interfaces:msg/GameStatus.idl
// generated code does not contain a copyright notice

#ifndef RM_DECISION_INTERFACES__MSG__DETAIL__GAME_STATUS__STRUCT_H_
#define RM_DECISION_INTERFACES__MSG__DETAIL__GAME_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/GameStatus in the package rm_decision_interfaces.
/**
  * v1.6.4 0x0001 比赛状态数据
 */
typedef struct rm_decision_interfaces__msg__GameStatus
{
  /// 当前比赛阶段 bit4-7 4:比赛中
  uint8_t game_progress;
  /// 当前阶段剩余时间
  uint16_t stage_remain_time;
  /// v1.6.4 0x0101
  /// 中心增益点的占领情况
  uint32_t event_data;
} rm_decision_interfaces__msg__GameStatus;

// Struct for a sequence of rm_decision_interfaces__msg__GameStatus.
typedef struct rm_decision_interfaces__msg__GameStatus__Sequence
{
  rm_decision_interfaces__msg__GameStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rm_decision_interfaces__msg__GameStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // RM_DECISION_INTERFACES__MSG__DETAIL__GAME_STATUS__STRUCT_H_
