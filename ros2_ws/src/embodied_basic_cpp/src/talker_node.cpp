#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class TalkerNode : public rclcpp::Node {
 public:
  TalkerNode() : Node("talker_node") {
    topic_name_ = declare_parameter<std::string>("topic_name", "embodied/status");
    message_prefix_ = declare_parameter<std::string>("message_prefix", "robot status");
    count_ = declare_parameter<int>("initial_count", 0);
    const int publish_period_ms = declare_parameter<int>("publish_period_ms", 500);

    publisher_ = create_publisher<std_msgs::msg::String>(topic_name_, 10);
    timer_ = create_wall_timer(
        std::chrono::milliseconds(publish_period_ms),
        std::bind(&TalkerNode::PublishStatus, this));

    RCLCPP_INFO(
        get_logger(),
        "Publishing to '%s' every %d ms, initial_count=%d",
        topic_name_.c_str(),
        publish_period_ms,
        count_);
  }

 private:
  void PublishStatus() {
    auto msg = std_msgs::msg::String();
    msg.data = message_prefix_ + " #" + std::to_string(count_++);
    publisher_->publish(msg);
    RCLCPP_INFO(get_logger(), "Published: '%s'", msg.data.c_str());
  }

  std::string topic_name_;
  std::string message_prefix_;
  int count_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TalkerNode>());
  rclcpp::shutdown();
  return 0;
}
