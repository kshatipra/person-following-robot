#include <memory>
#include <rclcpp/rclcpp.hpp>

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto battery = std::make_shared<rclcpp::Node>("Battery");
    RCLCPP_INFO(battery->get_logger(), "Battery is full!");
    rclcpp::spin(battery);
    rclcpp::shutdown();
    return 0;
}