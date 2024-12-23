# v1.6.4 0x0201 机器人性能体系数据
uint8 robot_id # 机器人ID （1~7->红，101~107->蓝
uint16 current_hp # 血量

# v1.6.4 0x0202 机器人状态
float64 chassis_power # 底盘功率
uint16 chassis_power_limit # 底盘功率限制
uint16 shooter_barre1_heat_limit # 枪口热量限制
uint16 shooter_17mm_1_barrel_heat # 第 1 个 17mm 发射机构的枪口热量


# v1.6.4 0x0203 机器人方位
float64 x # 单位：m
float64 y
float64 angle # 测速模块的朝向

# 经下位机处理后的数据
bool team_color # 队伍颜色 0->红 1->蓝
bool is_attacked # 是否受到攻击 0->未受到攻击 1->受到攻击

