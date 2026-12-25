#include <memory>
#include <rclcpp/rclcpp.hpp>
#include "sensor_msgs/msg/laser_scan.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("scan_reader");

    auto subscription = node->create_subscription<sensor_msgs::msg::LaserScan>(
        "scan", 10,
        [&](const sensor_msgs::msg::LaserScan &scan)
        {
            // Runs each time a scan arrives
            float closest = 100.0;
            for (float distance : scan.ranges)
            {
                if (distance < closest)
                {
                    closest = distance;
                }
            }
            RCLCPP_INFO(node->get_logger(), "Closest thing: %.2f m", closest);
        }); // the scan work ends here

    // Runs once: wait for scans until Ctrl+C
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}