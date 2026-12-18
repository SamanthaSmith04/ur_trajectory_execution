# Universal Robotics Trajectory Execution

Baseline setup to run trajectory execution from a [JointTrajectory Message](https://docs.ros.org/en/noetic/api/trajectory_msgs/html/msg/JointTrajectory.html) using the [Joint Trajectory Controller](https://control.ros.org/rolling/doc/ros2_controllers/joint_trajectory_controller/doc/userdoc.html). Also provides a basic behavior tree and RViz Panel for loading a JointTrajectory from a YAML file and calling motion execution. This is set up to be easily modifiable for any UR robot, and the behavior tree can be changed to fit different use cases.

## Workspace Setup
```bash
export WS_DIR="~/ws_ur_trajectory_execution
mkdir -p $WS_DIR/src
```

Clone this repository into the `src` directory

```bash
vcs import $WS_DIR/src < $WS_DIR/src/ur_trajectory_execution/dependencies.repos
```


## Building Workspace
```bash
cd $WS_DIR
colcon build
source install/setup.bash
```

## Running Program

The PC must be on the same network as the UR controller and the `robot_ip` launch parameter must match the IP address of the robot. To execute motion, [External Control](https://docs.universal-robots.com/Universal_Robots_ROS2_Documentation/rolling/doc/ur_client_library/doc/setup/robot_setup.html) must be set up on the robot and running with the correct PC IP address.

```bash
ros2 launch motion_execution_bt_application start.launch.xml
```

To run the preview robot in simulation to check trajectory plans:
```bash
ros2 launch motion_execution_bt_application start.launch.xml sim_robot:=True
```

The desired JointTrajectory must be loaded as a YAML file in the following format:

```yaml
header:
  stamp:
    sec: 0
    nanosec: 0
  frame_id: base_link
joint_names:
  - shoulder_pan_joint
  - shoulder_lift_joint
  - elbow_joint
  - wrist_1_joint
  - wrist_2_joint
  - wrist_3_joint
points:
  - positions:
      - 0.0
      - -1.5708
      - 1.5708
      - 0.0
      - 1.5708
      - 0.0
    velocities:
      - 0.0
      - 0.0
      - 0.0
      - 0.0
      - 0.0
      - 0.0
    accelerations:
      - 0.0
      - 0.0
      - 0.0
      - 0.0
      - 0.0
      - 0.0
    effort: [] # Will be ignored during execution
    time_from_start:
      sec: 0
      nanosec: 0
  - positions:
    ....
```

The YAML file will be decoded (and can be encoded) with the following [YAML serialization/deserialization header](https://github.com/SamanthaSmith04/behavior-tree-examples/blob/main/bt_common_nodes/include/yaml_utils.hpp).
