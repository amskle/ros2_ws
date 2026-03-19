cmake_minimum_required(VERSION 3.8)
project(system_monitor)


if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ── 查找依赖包
find_package(ament_cmake     REQUIRED)
find_package(rclcpp          REQUIRED)
find_package(std_msgs        REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Qt5（优先）或 Qt6
find_package(Qt5 COMPONENTS Core Widgets QUIET)
if(NOT Qt5_FOUND)
  find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
  set(QT_LIBS Qt6::Core Qt6::Widgets)
else()
  set(QT_LIBS Qt5::Core Qt5::Widgets)
endif()

# Qt 自动处理 MOC / UIC / RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# ── 自定义消息类型
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/SystemInfo.msg"
  DEPENDENCIES builtin_interfaces
)

# 等待接口生成完成
ament_export_dependencies(rosidl_default_runtime)

# 获取 rosidl 目标前缀（Humble 及以上）
rosidl_get_typesupport_target(cpp_typesupport_target
  ${PROJECT_NAME} rosidl_typesupport_cpp)

# ── 发布者可执行文件
add_executable(publisher_node
  src/publisher_node.cpp
)
ament_target_dependencies(publisher_node
  rclcpp
  builtin_interfaces
)
target_link_libraries(publisher_node
  ${cpp_typesupport_target}
)
target_include_directories(publisher_node PRIVATE
  ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_cpp
)

# ── 订阅者（Qt GUI）可执行文件 
add_executable(subscriber_gui_node
  src/subscriber_gui_node.cpp
)
ament_target_dependencies(subscriber_gui_node
  rclcpp
  builtin_interfaces
)
target_link_libraries(subscriber_gui_node
  ${cpp_typesupport_target}
  ${QT_LIBS}
)
target_include_directories(subscriber_gui_node PRIVATE
  ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_cpp
)

# ── 安装 
install(TARGETS
  publisher_node
  subscriber_gui_node
  DESTINATION lib/${PROJECT_NAME}
)

# ── 测试 
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

if(MSVC)
    add_compile_options(/utf-8)
endif()

ament_package()
