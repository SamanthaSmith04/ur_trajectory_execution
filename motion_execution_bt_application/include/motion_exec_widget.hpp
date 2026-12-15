#pragma once

#include "ament_index_cpp/get_package_share_directory.hpp"
#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/blackboard.h"
#include "rclcpp/node.hpp"
#include "QWidget"


namespace Ui {
  class MotionExecGUI;
}
namespace motion_exec_widget 
{

class MotionExecGUI : public QWidget
{

  Q_OBJECT

  public:
    explicit MotionExecGUI(rclcpp::Node::SharedPtr ros_node, QWidget *parent = nullptr);

    ~MotionExecGUI();

  private:
    rclcpp::Node::SharedPtr ros_node_;
    Ui::MotionExecGUI* ui_;
    BT::Tree tree;
    BT::Blackboard::Ptr blackboard;
};

} // namespace motion_exec_widget