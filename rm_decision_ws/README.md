决策工作空间

# rm_behavior_tree

> 本仓库为 [RM2025_CUHKsz_auto_sentry_ws](https://github.com/120090162/RM2025_CUHKsz_auto_sentry_ws) 的子模块，**与本仓库中的其他模块存在依赖关系**

基于 BehaviorTree.CPP 的 Robomaster 哨兵决策树，与导航模块和自瞄模块基于 ROS2 topic 和 action 进行信息传递，预期通过Unity实现仿真调试。

## 文件结构

- BehaviorTree.ROS2

    forcked from [BehaviorTree/BehaviorTree.ROS2](https://github.com/BehaviorTree/BehaviorTree.ROS2), provides a standard way to implement:

  - Action clients
  - Service Clients
  - Topic Subscribers
  - Topic Publishers

- rm_behavior_tree

    Robomaster 哨兵决策树部分  

    现有节点:
    - move_around 在当前位置附近随机移动
    - occupy_center 占领中心点
    - retreat 返回补给区
    - robot_control 控制云台扫描和底盘转速
    - sub_all_robot_hp 获取所有机器人血量
    - sub_game_status 获取比赛状态
    - sub_robot_status 获取机器人状态
    - sub_armors 获取扫描装甲板信息
    - is_attacked 是否受到攻击
    - is_center_occupied 中心点是否被占领
    - is_detect_enemy 是否检测到敌方机器人
    - is_friend_ok  是否友方机器人状态良好
    - is_game_time 是否比赛时间
    - is_status_ok 机器人状态是否良好
    - rate_controller 装饰节点，控制节点执行频率


- rm_decision_interfaces

    对接裁判系统的自定义 ROS 消息类型

## 环境配置

当前开发环境为 Ubuntu22.04, ROS2 humble, BehaviorTree.CPP 4.5

1. 安装依赖

    ```sh
    sudo apt install ros-humble-behaviortree-cpp
    ```

2. 克隆仓库

    ```sh
    git clone https://github.com/120090162/RM2025_CUHKsz_auto_sentry_ws.git
    cd rm_decision_ws
    ```

3. 编译

    ```sh
    colcon build --symlink-install --cmake-args -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    ```

## 使用方法

1. 开启 [虚拟裁判系统话题发布](./rm_decision_interfaces/publish_script.sh)

    ```sh
    ./rm_decision_ws/rm_decision_interfaces/publish_script.sh
    ```

2. 启动行为树

    ```sh
    ros2 launch rm_behavior_tree rm_behavior_tree.launch.py \
    style:=default \
    use_sim_time:=True
    ```

    `style` 参数与决策树预设文件名一致，默认为default，待加入更多预设。

## 当前的行为树预设

- `default`  
    默认行为树预设，
    1. 比赛开始后先抢占中心，如果中心未被占领则继续前往，如果中心被敌方占领则进攻
    2. 占领中心后原地开启小陀螺模式，血量低于50则撤退（小陀螺最大转速 2.3pi/rad）
    3. 复活后返回补给区

## 使用 Groot 可视化行为树

1. 下载 [Groot Linux installer](https://www.behaviortree.dev/groot)

2. 安装 Groot

    ```sh
    chmod +x Groot2-*-linux-installer.run
    ./Groot2-*-linux-installer.run
    ```

3. 运行 Groot

    ```sh
    cd ~/Groot2/bin
    ./groot2
    ```

4. 在 Groot 中打开 [Project.btproj](./rm_behavior_tree/config/Project.btproj)
