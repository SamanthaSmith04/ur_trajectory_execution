#include "motion_exec_widget.hpp"
#include "QApplication"
#include "rclcpp/rclcpp.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    QApplication app(argc, argv);

    // Create ROS2 Node
    auto node = std::make_shared<rclcpp::Node>("motion_exec_widget_node");

    // Start GUI application
    motion_exec_widget::MotionExecGUI form(node, nullptr);
    form.show();
    auto ret = app.exec();

    rclcpp::shutdown();
    return ret;
}
