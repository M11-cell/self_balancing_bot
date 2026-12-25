cmake_minimum_required(VERSION 3.20)
project(pid_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rcl_interfaces REQUIRED)

add_subdirectory(pid)

add_executable(pid_controller src/pid_controller_node.cpp)
target_include_directories(pid_controller PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(pid_controller PUBLIC 
  pid
  rclcpp::rclcpp
  std_msgs::std_msgs
  rcl_interfaces::rcl_interfaces

)

install(TARGETS pid_controller
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
