cmake_minimum_required(VERSION 3.19)
project(motion_exec_bt_application LANGUAGES CXX)

# Find packages
find_package(ament_cmake REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(behaviortree_cpp REQUIRED)
find_package(behaviortree_ros2 REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)
find_package(rclcpp REQUIRED)
find_package(rviz_common REQUIRED)
find_package(pluginlib REQUIRED)
find_package(bt_common_nodes REQUIRED)

find_package(MPI REQUIRED)
if(NOT TARGET MPI::MPI_C)
  add_library(MPI::MPI_C INTERFACE IMPORTED)
  set_target_properties(MPI::MPI_C PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${MPI_C_INCLUDE_PATH}"
    INTERFACE_LINK_LIBRARIES "${MPI_C_LIBRARIES}"
  )
endif()
# Qt configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
# Source files
set(UIS
    src/motion_exec.ui
)

qt5_wrap_ui(UI_HEADERS ${UIS})

set(SRCS ${UI_HEADERS}
    src/motion_exec_widget.cpp
    include/motion_exec_widget.hpp
)

# Common dependencies for all targets
set(COMMON_DEPS
    ament_index_cpp
    behaviortree_cpp
    behaviortree_ros2
    rclcpp
    bt_common_nodes
)

# Shared library
add_library(motion_exec_qt_gui_lib SHARED ${SRCS} ${UIS})

target_include_directories(motion_exec_qt_gui_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
    ${PCL_INCLUDE_DIRS}
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${bt_common_nodes_INCLUDE_DIRS}>
)

ament_target_dependencies(motion_exec_qt_gui_lib ${COMMON_DEPS})

target_link_libraries(motion_exec_qt_gui_lib
    Qt5::Widgets
)

# Main executable
add_executable(motion_exec_qt_gui src/main.cpp)
target_link_libraries(motion_exec_qt_gui motion_exec_qt_gui_lib)

# RViz plugin
add_library(motion_exec_gui_panel SHARED src/motion_exec_rviz_panel.cpp)

target_include_directories(motion_exec_gui_panel PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(motion_exec_gui_panel 
    motion_exec_qt_gui_lib
    rviz_common::rviz_common
    pluginlib::pluginlib
)

ament_target_dependencies(motion_exec_gui_panel
    ${COMMON_DEPS}
    rviz_common
    pluginlib
)

# Installation
install(TARGETS 
    motion_exec_qt_gui
    motion_exec_qt_gui_lib
    motion_exec_gui_panel
    EXPORT ${PROJECT_NAME}_targets
    RUNTIME DESTINATION lib/${PROJECT_NAME}
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY config launch DESTINATION share/${PROJECT_NAME})
install(DIRECTORY include/ DESTINATION include)
# Package export
ament_export_targets(${PROJECT_NAME}_targets HAS_LIBRARY_TARGET)
ament_export_dependencies(${COMMON_DEPS} rviz_common pluginlib Qt5)
ament_export_libraries(motion_exec_qt_gui_lib)
pluginlib_export_plugin_description_file(rviz_common config/motion_exec_rviz_panel_plugin_description.xml)
ament_package()