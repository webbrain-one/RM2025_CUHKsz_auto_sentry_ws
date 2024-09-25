import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    config = os.path.join(get_package_share_directory('serial_driver_ws'), 'config','serial_driver_upper.yaml', 'serial_driver_lower.yaml')

    return LaunchDescription([
        Node(
            package='serial_driver_ws',
            executable='serial_driver_upper',
            name='serial_driver_upper',
            output='screen',
            parameters=[config]
        ),
        Node(
            package='serial_driver_ws',
            executable='serial_driver_lower',
            name='serial_driver_lower',
            output='screen',
            parameters=[config]
        )
    ])