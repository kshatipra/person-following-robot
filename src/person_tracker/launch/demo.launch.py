"""Starts the simulator, the tracker and the follower together.

    ros2 launch person_tracker demo.launch.py
    ros2 launch person_tracker demo.launch.py log_file:=drive.csv
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    log_file = ParameterValue(LaunchConfiguration('log_file'), value_type=str)
    return LaunchDescription([
        DeclareLaunchArgument('log_file', default_value='', description='Save the drive as a CSV file'),
        Node(package='person_tracker', executable='simulator', output='screen',
             parameters=[{'log_file': log_file}]),
        Node(package='person_tracker', executable='tracker', output='screen'),
        Node(package='person_tracker', executable='follower', output='screen'),
    ])
