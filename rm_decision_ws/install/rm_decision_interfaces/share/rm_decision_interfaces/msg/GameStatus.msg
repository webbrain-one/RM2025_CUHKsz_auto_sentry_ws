# v1.6.4 0x0001 比赛状态数据
uint8 game_progress # 当前比赛阶段 bit4-7 4:比赛中
uint16 stage_remain_time # 当前阶段剩余时间

# v1.6.4 0x0101
uint32 event_data # 中心增益点的占领情况 
# bit30-31 0 为未被占领，1 为被己方占领，2 为被对方占领，3 为被双方占领。