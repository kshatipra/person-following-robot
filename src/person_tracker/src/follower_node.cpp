// Listens to the person's position and tells the robot how to move.
#include <chrono>
#include <memory>
#include <optional>

#include "geometry_msgs/msg/point_stamped.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "person_tracker/follow_control.hpp"
#include "rclcpp/rclcpp.hpp"

class FollowerNode : public rclcpp::Node
{
public:
    FollowerNode() : Node("follower")
    {
        publisher_ = create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
        subscription_ = create_subscription<geometry_msgs::msg::PointStamped>(
            "person_position", 10, [this](const geometry_msgs::msg::PointStamped &message) {
                person_ = Point{message.point.x, message.point.y};
                last_seen_time_ = now();
            });
        // The timer also runs when no messages arrive, so a lost person always stops the robot.
        timer_ = create_wall_timer(std::chrono::milliseconds(100), [this] { send_speed(); });
    }

private:
    void send_speed()
    {
        Speed speed;  // starts as "stand still"
        if (person_) {
            const double seconds_lost = (now() - last_seen_time_).seconds();
            if (seconds_lost < 0.5) {
                speed = follow(*person_);
            } else if (seconds_lost < 8.0) {
                speed = search(*person_);
            }  // after that: stand still and wait
        }

        geometry_msgs::msg::Twist message;
        message.linear.x = speed.forward;
        message.angular.z = speed.turn;
        publisher_->publish(message);
    }

    std::optional<Point> person_;
    rclcpp::Time last_seen_time_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FollowerNode>());
    rclcpp::shutdown();
    return 0;
}
