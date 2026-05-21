FROM ros:humble-ros-base

SHELL ["/bin/bash", "-c"]

ENV DEBIAN_FRONTEND=noninteractive
ENV ROS_DISTRO=humble

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    git \
    python3-colcon-common-extensions \
    python3-rosdep \
    ros-humble-demo-nodes-cpp \
    ros-humble-ros2launch \
    && rm -rf /var/lib/apt/lists/*

RUN rosdep update || true

WORKDIR /workspaces/ros_project/ros2_ws

CMD ["bash"]
