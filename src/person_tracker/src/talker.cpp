#include <memory>
#include "rclcpp/rclcpp.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("talker");
    RCLCPP_INFO(node->get_logger(), "Hello, I am alive!");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}