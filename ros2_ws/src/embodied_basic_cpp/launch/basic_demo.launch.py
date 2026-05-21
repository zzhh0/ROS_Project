from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='embodied_basic_cpp',
            executable='talker_node',
            name='talker',
            output='screen',
            parameters=[{
                'topic_name': 'embodied/status',
                'message_prefix': 'docker ros2 demo',
                'publish_period_ms': 500,
                'initial_count': 1,
            }],
        ),
        Node(
            package='embodied_basic_cpp',
            executable='listener_node',
            name='listener',
            output='screen',
            parameters=[{
                'topic_name': 'embodied/status',
            }],
        ),
        Node(
            package='embodied_basic_cpp',
            executable='counter_service_node',
            name='counter_service',
            output='screen',
            parameters=[{
                'service_name': 'embodied/increment_counter',
                'initial_count': 0,
            }],
        ),
    ])

