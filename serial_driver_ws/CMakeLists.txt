cmake_minimum_required(VERSION 3.5)
project(serial_driver_ws)

# Use C++11
add_compile_options(-std=c++11)

# directory of packages
set(auto_aim_interfaces_DIR "RM2024_SMBU_auto_sentry_ws_upd0921/rm_vision_ws/src/rm_auto_aim/auto_aim_interfaces")

# Find dependencies
# 要包括ament_target_dependencies中的所有东西。

# base
find_package(geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(serial_driver REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)

# upper
find_package(ament_cmake REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(auto_aim_interfaces REQUIRED)
find_package(rm_decision_interfaces REQUIRED)

# lower
find_package(sensor_msgs REQUIRED)
find_package(class_loader REQUIRED)

# Specify additional locations of header files
include_directories(
  include
  ${geometry_msgs_INCLUDE_DIRS}
  ${visualization_msgs_INCLUDE_DIRS}
  ${rclcpp_INCLUDE_DIRS} # previous
  ${serial_driver_INCLUDE_DIRS} 
  ${std_msgs_INCLUDE_DIRS} # previous
  ${std_srvs_INCLUDE_DIRS} 
  ${ament_cmake_INCLUDE_DIRS}
  ${tf2_INCLUDE_DIRS}
  ${tf2_ros_INCLUDE_DIRS}
  ${tf2_geometry_msgs_INCLUDE_DIRS}
  ${auto_aim_interfaces_INCLUDE_DIRS}
  ${rm_decision_interfaces_INCLUDE_DIRS}
  ${sensor_msgs_INCLUDE_DIRS}
  ${class_loader_INCLUDE_DIRS}
)

# Declare a C++ library
add_library(${PROJECT_NAME}
  src/crc.cpp
)


# Add executables
add_executable(serial_driver_base src/serial_driver_base.cpp)
ament_target_dependencies(
  serial_driver_base 
  geometry_msgs 
  visualization_msgs 
  rclcpp 
  serial_driver 
  std_msgs 
  std_srvs 
# 不需要写这些，因为会自动添加？
# future \
# memory \
# string \ 
# trhead \
# vector \
# cstdint\ functional \map
)
add_executable(serial_driver_upper src/serial_driver_upper.cpp)
ament_target_dependencies(
  serial_driver_upper 
  tf2 
  tf2_ros 
  tf2_geometry_msgs 
  auto_aim_interfaces 
  rm_decision_interfaces 
  rclcpp 
  std_msgs 
  geometry_msgs   
  visualization_msgs
)

add_executable(serial_driver_lower src/serial_driver_lower.cpp)
ament_target_dependencies(
  serial_driver_lower 
  rclcpp 
  std_msgs 
  geometry_msgs
  visualization_msgs 
  rm_decision_interfaces 
  sensor_msgs
  class_loader # the last line in serial_driver_lower.cpp
  )
  
# Install targets
install(TARGETS
  serial_driver_upper
  serial_driver_lower
  DESTINATION lib/${PROJECT_NAME}
)

# Install include directories
install(DIRECTORY include/
  DESTINATION include/
)

# Ament package
ament_package()