cmake_minimum_required(VERSION 3.20)
project(person_tracker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

if(APPLE)
  add_link_options(-Wl,-dead_strip_dylibs)
endif()

# First steps with ROS 2
add_executable(talker src/talker.cpp)
target_link_libraries(talker rclcpp::rclcpp)

add_executable(battery src/battery.cpp)
target_link_libraries(battery rclcpp::rclcpp)

add_executable(scan_reader src/scan_reader.cpp)
target_link_libraries(scan_reader rclcpp::rclcpp ${sensor_msgs_TARGETS})

# The thinking part. It does not use ROS, so it can be tested without a robot.
add_library(person_logic STATIC src/person_finder.cpp src/follow_control.cpp)
target_include_directories(person_logic PUBLIC include)

# The person-following robot
add_executable(tracker src/tracker_node.cpp)
target_link_libraries(tracker person_logic rclcpp::rclcpp ${geometry_msgs_TARGETS} ${sensor_msgs_TARGETS})

add_executable(follower src/follower_node.cpp)
target_link_libraries(follower person_logic rclcpp::rclcpp ${geometry_msgs_TARGETS})

add_executable(simulator src/simulator_node.cpp)
target_link_libraries(simulator rclcpp::rclcpp ${geometry_msgs_TARGETS} ${sensor_msgs_TARGETS})

install(TARGETS talker battery scan_reader tracker follower simulator
  DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_person_finder test/test_person_finder.cpp)
  target_link_libraries(test_person_finder person_logic)
  ament_add_gtest(test_follow_control test/test_follow_control.cpp)
  target_link_libraries(test_follow_control person_logic)
endif()

ament_package()
