cmake_minimum_required(VERSION 3.8)
project(embodied_basic_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)

add_executable(talker_node src/talker_node.cpp)
ament_target_dependencies(talker_node rclcpp std_msgs)

add_executable(listener_node src/listener_node.cpp)
ament_target_dependencies(listener_node rclcpp std_msgs)

add_executable(counter_service_node src/counter_service_node.cpp)
ament_target_dependencies(counter_service_node rclcpp std_srvs)

add_executable(counter_client_node src/counter_client_node.cpp)
ament_target_dependencies(counter_client_node rclcpp std_srvs)

install(TARGETS
  talker_node
  listener_node
  counter_service_node
  counter_client_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
