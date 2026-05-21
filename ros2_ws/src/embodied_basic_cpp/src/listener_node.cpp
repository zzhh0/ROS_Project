#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class ListenerNode : public rclcpp::Node {
 public:
  ListenerNode() : Node("listener_node") {
    topic_name_ = declare_parameter<std::string>("topic_name", "embodied/status");
    subscription_ = create_subscription<std_msgs::msg::String>(
        topic_name_,
        10,
        std::bind(&ListenerNode::OnStatus, this, std::placeholders::_1));

    RCLCPP_INFO(get_logger(), "Listening on '%s'", topic_name_.c_str());
  }

 private:
  void OnStatus(const std_msgs::msg::String::SharedPtr msg) const {
    RCLCPP_INFO(get_logger(), "Received: '%s'", msg->data.c_str());
  }

  std::string topic_name_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ListenerNode>());
  rclcpp::shutdown();
  return 0;
}
