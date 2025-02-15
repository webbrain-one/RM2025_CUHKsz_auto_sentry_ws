# RM2025_CUHKsz_auto_sentry_ws

香港中文大学（深圳）过岗龙战队 Robomaster 2025 赛季 自动哨兵上位机算法

开发过程需要自行每人先开一个branch，等功能验证后再合并到main中

启动rm_serial_ext指令
```bash
ros2 launch serial_bringup serial_driver.launch.py
```

固定串口ttyACM0, ttyACM1
```bash
udevadm info /dev/ttyACM0
udevadm info /dev/ttyACM1
// 记住第一行kernels的信息例如"1-4:1.0"这种
cd /etc/udev/rules.d
sudo gedit rm_serial.rules   //需要权限
// 输入
ACTION=="add",KERNELS=="1-4:1.0",SUBSYSTEMS=="usb",MODE:="0777",SYMLINK+="up_serial"
ACTION=="add",KERNELS=="1-1:1.0",SUBSYSTEMS=="usb",MODE:="0777",SYMLINK+="down_serial"

down_serial是黑色线连蓝色口, ttyACM1
up_serial是下面那个口, ttyACM0, 先插

// 拔掉usb输入
sudo service udev reload
sudo service udev restart

```
```bash
colcon build --symlink-install

sudo chmod 777 /dev/ttyACM0
sudo chmod 777 /dev/ttyACM1

```