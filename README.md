# ur_trajectory_execution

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
```bash
ros2 launch motion_execution_bt_application start.launch.xml
```
