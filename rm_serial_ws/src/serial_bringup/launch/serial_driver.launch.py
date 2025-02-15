import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    up_config = os.path.join(
        get_package_share_directory("up_serial_driver"),
        "config",
        "serial_driver.yaml",
    )
    down_config = os.path.join(
        get_package_share_directory("down_serial_driver"),
        "config",
        "serial_driver.yaml",
    )

    rm_serial_up_node = Node(
        package="up_serial_driver",
        executable="up_serial_driver_node",
        namespace="",
        output="screen",
        emulate_tty=True,
        parameters=[up_config],
    )
    rm_serial_down_node = Node(
        package="down_serial_driver",
        executable="down_serial_driver_node",
        namespace="",
        output="screen",
        emulate_tty=True,
        parameters=[down_config],
    )

    return LaunchDescription([rm_serial_up_node, rm_serial_down_node])
