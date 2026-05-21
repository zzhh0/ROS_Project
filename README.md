# ROS 2 Docker Sprint: C++ Basics

This repository is a Docker-first ROS 2 Humble practice workspace for quickly building ROS 2 credibility with C++ nodes, topics, services, parameters, and launch files.

## What This Demo Shows

- A C++ publisher that emits status messages on `embodied/status`.
- A C++ subscriber that receives and logs those messages.
- A C++ service server that increments an internal counter.
- A C++ service client that calls the counter service.
- A launch file that starts the core demo nodes together.
- A reproducible Docker environment for ROS 2 Humble.

## Prerequisites

Install either Docker Desktop or a Docker-compatible runtime such as Colima.
This machine is verified with Colima on macOS:

```bash
colima start
docker --version
docker compose version
```

Verified local versions:

- Docker CLI: `29.5.1`
- Docker Compose: `5.1.3`
- Colima: `0.10.1`

## Start The ROS 2 Container

Build and enter the development container:

```bash
docker compose build
docker compose run --rm ros2-dev bash
```

Inside the container, confirm ROS 2 is available:

```bash
source /opt/ros/humble/setup.bash
ros2 --help
```

Optional official smoke test in two terminals:

```bash
ros2 run demo_nodes_cpp talker
ros2 run demo_nodes_cpp listener
```

## Build

Run these commands inside the container:

```bash
cd /workspaces/ros_project/ros2_ws
source /opt/ros/humble/setup.bash
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

## Run Topic Demo

Terminal 1:

```bash
ros2 run embodied_basic_cpp talker_node --ros-args \
  -p topic_name:=embodied/status \
  -p message_prefix:="docker ros2 demo" \
  -p publish_period_ms:=500 \
  -p initial_count:=1
```

Terminal 2:

```bash
ros2 run embodied_basic_cpp listener_node --ros-args \
  -p topic_name:=embodied/status
```

Useful topic inspection:

```bash
ros2 topic list
ros2 topic info /embodied/status
ros2 topic echo /embodied/status
```

## Run Service Demo

Terminal 1:

```bash
ros2 run embodied_basic_cpp counter_service_node
```

Terminal 2:

```bash
ros2 run embodied_basic_cpp counter_client_node
```

Useful service inspection:

```bash
ros2 service list
ros2 service type /embodied/increment_counter
ros2 service call /embodied/increment_counter std_srvs/srv/Trigger {}
```

## Run Launch Demo

```bash
ros2 launch embodied_basic_cpp basic_demo.launch.py
```

In another container shell:

```bash
docker compose run --rm ros2-dev bash
cd /workspaces/ros_project/ros2_ws
source /opt/ros/humble/setup.bash
source install/setup.bash
ros2 run embodied_basic_cpp counter_client_node
```

## Mental Model

- Node: an executable ROS 2 process with a clear responsibility.
- Topic: asynchronous publish/subscribe communication for streaming data.
- Service: synchronous request/response communication for commands or queries.
- Parameter: runtime configuration passed through launch files or CLI flags.
- Launch: reproducible orchestration for starting multiple nodes together.

## Week 1 Checklist

- Day 1: Install Docker Desktop and enter the ROS 2 Humble container.
- Day 2: Build and run the publisher.
- Day 3: Build and run the subscriber; inspect topics.
- Day 4: Build and run the service/client pair.
- Day 5: Change parameters from the CLI and observe behavior.
- Day 6: Start the demo through the launch file.
- Day 7: Record a one-minute terminal demo and publish the repository.
