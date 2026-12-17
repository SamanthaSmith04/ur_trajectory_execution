#include "motion_exec_widget.hpp"

#include <action_nodes.hpp>
#include <condition_nodes.hpp>
#include <bt_ros_nodes.hpp>
#include <QAbstractButton>
#include <QTimer>
#include "ui_motion_exec.h" // will always be "ui_" + <ui file name> + ".h"

namespace motion_exec_widget
{

MotionExecGUI::MotionExecGUI(rclcpp::Node::SharedPtr ros_node, QWidget *parent)
    : QWidget(parent), ros_node_(ros_node), ui_(new Ui::MotionExecGUI)
{

  // find the file for the behavior tree configuration
  std::string package_path = ament_index_cpp::get_package_share_directory("motion_exec_bt_application");
  std::string gui_bt_file = package_path + "/config/aims_motion_exec_bt.xml";  

  // initialize the UI for the GUI
  ui_->setupUi(this);

  blackboard = BT::Blackboard::create();

  // Set blackboard variables
  blackboard->set("main_gui", static_cast<QWidget*>(this));
  blackboard->set("motion_exec_push_button", static_cast<QAbstractButton*>(ui_->motion_exec_push_button));
  blackboard->set("load_traj_from_yaml_push_button", static_cast<QAbstractButton*>(ui_->load_traj_from_yaml_push_button));
  blackboard->set("messages_text_edit", static_cast<QTextEdit*>(ui_->messages_text_edit));
  blackboard->set("project_folder", std::string("/.aims/motion_exec/")); // to be set when a project is loaded

  BT::BehaviorTreeFactory factory;

  RCLCPP_INFO(ros_node_->get_logger(), "Behavior Tree created from file: %s", gui_bt_file.c_str());
  
  // Connect parameters to the tree
  factory.registerNodeType<bt_common_nodes::WaitForGuiInput>("WaitForGuiInput");
  factory.registerNodeType<bt_common_nodes::WaitForGuiInput>("WaitForGuiInputOnTick");
  factory.registerNodeType<bt_common_nodes::OpenFileDialog>("OpenFileDialog");
  factory.registerNodeType<bt_common_nodes::LoadMotionPlanFromYAML>("LoadMotionPlanFromYAML");
  factory.registerNodeType<bt_common_nodes::AddMsgToTextEdit>("AddMsgToTextEdit");
  factory.registerNodeType<bt_common_nodes::ProcessTraj>("ProcessTraj");
  
  // link ros topics, services, and actions
  auto pub_traj_params = BT::RosNodeParams(ros_node_, "trajectory");
  factory.registerNodeType<bt_common_nodes::PubTrajectoryPreview>("PubTrajectoryPreview", pub_traj_params);
  auto current_joint_state_params = BT::RosNodeParams(ros_node_, "joint_states");
  factory.registerNodeType<bt_common_nodes::ReplaceStartState>("ReplaceStartState", current_joint_state_params);
  auto follow_joint_traj_params = BT::RosNodeParams(ros_node_, "joint_trajectory_controller/follow_joint_trajectory");
  factory.registerNodeType<bt_common_nodes::ExecuteMotionPlan>("ExecuteMotionPlan", follow_joint_traj_params);

  tree = factory.createTreeFromFile(gui_bt_file, blackboard);

  // Start ticking BehaviorTree
  QTimer *tree_timer = new QTimer(this);
  QObject::connect(tree_timer, &QTimer::timeout, [this]() {
      BT::NodeStatus status = this->tree.tickOnce();
  });
  tree_timer->start(10); // Tick every 10 ms

}

MotionExecGUI::~MotionExecGUI()
{
  delete ui_;
}

} // namespace motion_exec_widget