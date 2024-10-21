from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    rm_serial_up_node = Node(
        package='rm_serial_ext',
        executable='rm_serial_ext_up_node',
        namespace='',
        output='screen',
        emulate_tty=True,
    )
    rm_serial_down_node = Node(
        package='rm_serial_ext',
        executable='rm_serial_ext_down_node',
        namespace='',
        output='screen',
        emulate_tty=True,
    )

    return LaunchDescription([rm_serial_up_node, rm_serial_down_node])
