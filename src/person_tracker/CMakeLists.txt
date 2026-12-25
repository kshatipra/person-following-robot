cmake_minimum_required(VERSION 3.20)
project(person_tracker)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

if(APPLE)
  add_link_options(-Wl,-dead_strip_dylibs)
endif()

add_executable(talker src/talker.cpp)
target_link_libraries(talker rclcpp::rclcpp)

add_executable(battery src/battery.cpp)
target_link_libraries(battery rclcpp::rclcpp)

add_executable(scan_reader src/scan_reader.cpp)
target_link_libraries(scan_reader rclcpp::rclcpp ${sensor_msgs_TARGETS})

install(TARGETS talker battery scan_reader DESTINATION lib/${PROJECT_NAME})

ament_package()