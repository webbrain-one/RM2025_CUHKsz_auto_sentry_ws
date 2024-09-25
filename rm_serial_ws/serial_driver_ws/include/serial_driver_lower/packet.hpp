#ifndef SERIAL_DRIVER_LOWER__PACKET_HPP_
#define SERIAL_DRIVER_LOWER__PACKET_HPP_

#include <algorithm>
#include <cstdint>
#include <vector>

namespace serial_driver_lower
{
  struct ReceivePacket
  {
    uint8_t header = 0x22;
    // float quat01;//IMU姿态四元数
    // float quat02;
    // float quat03;
    // float quat04;
    // float gyro01;//角加速度
    // float gyro02;
    // float gyro03;
    // float accel01;//线加速度
    // float accel02;
    // float accel03;

    uint16_t red_1_robot_hp;
    uint16_t red_2_robot_hp;
    uint16_t red_3_robot_hp;
    uint16_t red_4_robot_hp;
    uint16_t red_5_robot_hp;
    uint16_t red_7_robot_hp;
    uint16_t red_outpost_hp;
    uint16_t red_base_hp;
    uint16_t blue_1_robot_hp;
    uint16_t blue_2_robot_hp;
    uint16_t blue_3_robot_hp;
    uint16_t blue_4_robot_hp;
    uint16_t blue_5_robot_hp;
    uint16_t blue_7_robot_hp;
    uint16_t blue_outpost_hp;
    uint16_t blue_base_hp;

    uint8_t game_progress;
    uint16_t stage_remain_time;

    uint8_t robot_id;
    uint16_t current_hp;
    uint16_t shooter_heat;
    bool team_color;
    bool is_attacked;

    bool is_stop;
    bool is_shoot;
    bool is_control;

    uint16_t checksum = 0;
  } __attribute__((packed));

  struct SendPacket
  {
    uint8_t header = 0x11;

    float linear_vx;
    float linear_vy;
    float linear_vz;

    float angular_x;
    float angular_y;
    float angular_z;

    uint16_t checksum = 0;
  } __attribute__((packed));

  struct PacketRC
  {
    // 遥控器，NUC发给下C板
    uint8_t header;
    float linear_vx;
    float linear_vy;
    float linear_vw;
    int mode;
    uint16_t checksum;
  }

  inline ReceivePacket fromVector(const std::vector<uint8_t> &data)
  {
    ReceivePacket packet;
    std::copy(data.begin(), data.end(), reinterpret_cast<uint8_t *>(&packet));
    return packet;
  }

  inline std::vector<uint8_t> toVector(const SendPacket &data)
  {
    std::vector<uint8_t> packet(sizeof(SendPacket));
    std::copy(
        reinterpret_cast<const uint8_t *>(&data),
        reinterpret_cast<const uint8_t *>(&data) + sizeof(SendPacket), packet.begin());
    return packet;
  }
  
  // 遥控器的toVector. nuc从上C板接收遥控器的包，并发给下C板。
  inline std::vector<uint8_t> toVector(const PacketRC &data)
  {
      std::vector<uint8_t> packet(sizeof(PacketRC));
      std::copy(
          reinterpret_cast<const uint8_t *>(&data),
          reinterpret_cast<const uint8_t *>(&data) + sizeof(PacketRC), packet.begin());
      return packet;
  }

} // namespace rm_serial_driver

#endif // RM_SERIAL_DRIVER__PACKET_HPP_
