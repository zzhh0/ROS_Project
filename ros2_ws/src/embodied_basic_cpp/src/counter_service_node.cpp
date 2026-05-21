#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

class CounterServiceNode : public rclcpp::Node {
 public:
  CounterServiceNode() : Node("counter_service_node") {
    count_ = declare_parameter<int>("initial_count", 0);
    service_name_ = declare_parameter<std::string>("service_name", "embodied/increment_counter");

    service_ = create_service<std_srvs::srv::Trigger>(
        service_name_,
        std::bind(
            &CounterServiceNode::OnTrigger,
            this,
            std::placeholders::_1,
            std::placeholders::_2));

    RCLCPP_INFO(
        get_logger(),
        "Counter service ready on '%s', initial_count=%d",
        service_name_.c_str(),
        count_);
  }

 private:
  void OnTrigger(
      const std::shared_ptr<std_srvs::srv::Trigger::Request> request,
      std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
    (void)request;
    ++count_;
    response->success = true;
    response->message = "counter=" + std::to_string(count_);
    RCLCPP_INFO(get_logger(), "Handled request: %s", response->message.c_str());
  }

  int count_;
  std::string service_name_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr service_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CounterServiceNode>());
  rclcpp::shutdown();
  return 0;
}
