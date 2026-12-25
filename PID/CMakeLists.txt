cmake_minimum_required(VERSION 3.20)
project(PID)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

add_executable(PID src/PID.cpp)
target_include_directories(PID PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(pid STATIC src/PID.cpp)
target_include_directories(pid PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

install(TARGETS PID
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()
