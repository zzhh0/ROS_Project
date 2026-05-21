#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

using namespace std::chrono_literals;

class CounterClientNode : public rclcpp::Node {
 public:
  CounterClientNode() : Node("counter_client_node") {
    service_name_ = declare_parameter<std::string>("service_name", "embodied/increment_counter");
    timeout_ms_ = declare_parameter<int>("timeout_ms", 3000);
    client_ = create_client<std_srvs::srv::Trigger>(service_name_);
  }

  bool CallService() {
    RCLCPP_INFO(get_logger(), "Waiting for service '%s'", service_name_.c_str());
    if (!client_->wait_for_service(std::chrono::milliseconds(timeout_ms_))) {
      RCLCPP_ERROR(get_logger(), "Service '%s' is not available", service_name_.c_str());
      return false;
    }

    auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
    auto future = client_->async_send_request(request);
    const auto result = rclcpp::spin_until_future_complete(
        get_node_base_interface(),
        future,
        std::chrono::milliseconds(timeout_ms_));

    if (result != rclcpp::FutureReturnCode::SUCCESS) {
      RCLCPP_ERROR(get_logger(), "Service call timed out");
      return false;
    }

    const auto response = future.get();
    RCLCPP_INFO(
        get_logger(),
        "Service response: success=%s message='%s'",
        response->success ? "true" : "false",
        response->message.c_str());
    return response->success;
  }

 private:
  std::string service_name_;
  int timeout_ms_;
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<CounterClientNode>();
  const bool ok = node->CallService();
  rclcpp::shutdown();
  return ok ? 0 : 1;
}

