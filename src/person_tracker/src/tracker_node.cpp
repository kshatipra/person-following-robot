// Listens to the LiDAR and publishes where the person is.
#include <memory>

#include "geometry_msgs/msg/point_stamped.hpp"
#include "person_tracker/person_finder.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

class TrackerNode : public rclcpp::Node
{
public:
    TrackerNode() : Node("tracker")
    {
        publisher_ = create_publisher<geometry_msgs::msg::PointStamped>("person_position", 10);
        subscription_ = create_subscription<sensor_msgs::msg::LaserScan>(
            "scan", 10, [this](const sensor_msgs::msg::LaserScan &scan) { on_scan(scan); });
    }

private:
    // Runs each time a scan arrives.
    void on_scan(const sensor_msgs::msg::LaserScan &scan)
    {
        const auto points =
            scan_to_points(scan.ranges, scan.angle_min, scan.angle_increment, scan.range_max);
        const auto person = finder_.update(find_person_sized_things(points));
        if (!person) {
            return;  // no message means: no person
        }

        geometry_msgs::msg::PointStamped message;
        message.header = scan.header;  // same time and same frame as the scan
        message.point.x = person->x;
        message.point.y = person->y;
        publisher_->publish(message);
    }

    PersonFinder finder_;
    rclcpp::Publisher<geometry_msgs::msg::PointStamped>::SharedPtr publisher_;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr subscription_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TrackerNode>());
    rclcpp::shutdown();
    return 0;
}
