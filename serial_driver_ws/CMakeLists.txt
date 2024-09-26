cmake_minimum_required(VERSION 3.5)
project(serial_driver_ws)

# Use C++11
add_compile_options(-std=c++11)

# directory of packages
set(auto_aim_interfaces_DIR "RM2024_SMBU_auto_sentry_ws_upd0921/rm_vision_ws/src/rm_auto_aim/auto_aim_interfaces")

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(geometry_msgs REQUIRED) 
find_package(tf2_ros REQUIRED)
find_package(auto_aim_interfaces REQUIRED)
find_package(rm_decision_interfaces REQUIRED)

# Specify additional locations of header files
include_directories(
  include
  ${rclcpp_INCLUDE_DIRS}
  ${std_msgs_INCLUDE_DIRS}
)

# Declare a C++ library
add_library(${PROJECT_NAME}
  src/crc.cpp
)

# Add executables
add_executable(serial_driver_upper src/serial_driver_upper.cpp)
ament_target_dependencies(serial_driver_upper rclcpp std_msgs geometry_msgs tf2_ros auto_aim_interfaces rm_decision_interfaces)

add_executable(serial_driver_lower src/serial_driver_lower.cpp)
ament_target_dependencies(serial_driver_lower rclcpp std_msgs geometry_msgs tf2_ros auto_aim_interfaces rm_decision_interfaces visualization_msgs)

# add_executable(serial_driver_lower src/serial_driver_lower.cpp)
# ament_target_dependencies(serial_driver_lower rclcpp visualization_msgs)

# Link libraries
# ament_target_dependencies(serial_driver_upper rclcpp std_msgs)
# ament_target_dependencies(serial_driver_lower rclcpp std_msgs)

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

## catkin cannot be used because this is ros2 not ros1

# ## Find catkin macros and libraries
# find_package(catkin REQUIRED COMPONENTS
#   roscpp
#   std_msgs
# )

# ## Declare a catkin package
# catkin_package(
#   INCLUDE_DIRS include
#   LIBRARIES serial_driver_ws
#   CATKIN_DEPENDS roscpp std_msgs
# )
