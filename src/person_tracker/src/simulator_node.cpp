// A tiny world instead of a real robot: a room, a walking person and a robot with a LiDAR.
// It listens to cmd_vel, moves the robot and publishes what the LiDAR would see.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <limits>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "geometry_msgs/msg/twist.hpp"
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

namespace
{

const double PI = 3.14159265358979;
const double STEP = 0.1;           // seconds between two scans
const double ROOM_X = 5.0;         // the walls are at x = -5, x = 5, y = -4 and y = 4
const double ROOM_Y = 4.0;
const double PERSON_RADIUS = 0.2;
const double PERSON_SPEED = 0.5;   // m/s
const double MAX_RANGE = 12.0;
const int BEAMS = 360;

struct Position
{
    double x;
    double y;
};

// The person walks from corner to corner and then starts again.
const std::vector<Position> PERSON_PATH = {{2.0, 0.0}, {3.5, 2.5}, {-3.0, 2.5}, {-3.5, -2.5}, {3.0, -2.5}};

// How far a beam flies until it hits one of the four walls.
double distance_to_wall(Position from, double angle)
{
    const double dx = std::cos(angle);
    const double dy = std::sin(angle);
    double distance = std::numeric_limits<double>::infinity();
    if (dx != 0.0) {
        distance = std::min(distance, ((dx > 0.0 ? ROOM_X : -ROOM_X) - from.x) / dx);
    }
    if (dy != 0.0) {
        distance = std::min(distance, ((dy > 0.0 ? ROOM_Y : -ROOM_Y) - from.y) / dy);
    }
    return distance;
}

// How far a beam flies until it hits the person (a circle), or infinity if it misses.
double distance_to_person(Position from, double angle, Position person)
{
    const double x = person.x - from.x;
    const double y = person.y - from.y;
    const double along = x * std::cos(angle) + y * std::sin(angle);
    const double miss_squared = x * x + y * y - along * along;
    if (along < 0.0 || miss_squared > PERSON_RADIUS * PERSON_RADIUS) {
        return std::numeric_limits<double>::infinity();
    }
    return along - std::sqrt(PERSON_RADIUS * PERSON_RADIUS - miss_squared);
}

}  // namespace

class SimulatorNode : public rclcpp::Node
{
public:
    SimulatorNode() : Node("simulator")
    {
        const std::string log_file = declare_parameter("log_file", std::string());
        if (!log_file.empty()) {
            log_.open(log_file);
            log_ << "time,robot_x,robot_y,robot_angle,person_x,person_y\n";
        }
        publisher_ = create_publisher<sensor_msgs::msg::LaserScan>("scan", 10);
        subscription_ = create_subscription<geometry_msgs::msg::Twist>(
            "cmd_vel", 10, [this](const geometry_msgs::msg::Twist &message) { speed_ = message; });
        timer_ = create_wall_timer(std::chrono::milliseconds(100), [this] { step(); });
    }

private:
    void step()
    {
        move_robot();
        move_person();
        publish_scan();
        time_ += STEP;

        const double distance = std::hypot(person_.x - robot_.x, person_.y - robot_.y);
        RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 2000, "Robot is %.2f m from the person", distance);
        if (log_.is_open()) {
            log_ << time_ << ',' << robot_.x << ',' << robot_.y << ',' << robot_angle_ << ','
                 << person_.x << ',' << person_.y << std::endl;
        }
    }

    void move_robot()
    {
        robot_angle_ += speed_.angular.z * STEP;
        robot_.x += speed_.linear.x * std::cos(robot_angle_) * STEP;
        robot_.y += speed_.linear.x * std::sin(robot_angle_) * STEP;
    }

    void move_person()
    {
        const Position goal = PERSON_PATH[next_corner_];
        const double distance = std::hypot(goal.x - person_.x, goal.y - person_.y);
        const double step_length = PERSON_SPEED * STEP;
        if (distance <= step_length) {
            next_corner_ = (next_corner_ + 1) % PERSON_PATH.size();
            return;
        }
        person_.x += (goal.x - person_.x) / distance * step_length;
        person_.y += (goal.y - person_.y) / distance * step_length;
    }

    void publish_scan()
    {
        sensor_msgs::msg::LaserScan scan;
        scan.header.stamp = now();
        scan.header.frame_id = "lidar";
        scan.angle_min = -PI;
        scan.angle_increment = 2.0 * PI / BEAMS;
        scan.angle_max = scan.angle_min + scan.angle_increment * (BEAMS - 1);
        scan.scan_time = STEP;
        scan.range_min = 0.05;
        scan.range_max = MAX_RANGE;
        for (int beam = 0; beam < BEAMS; ++beam) {
            const double angle = robot_angle_ + scan.angle_min + beam * scan.angle_increment;
            const double distance =
                std::min(distance_to_wall(robot_, angle), distance_to_person(robot_, angle, person_));
            scan.ranges.push_back(distance + noise_(random_));
        }
        publisher_->publish(scan);
    }

    Position robot_{0.0, 0.0};
    double robot_angle_ = 0.0;
    Position person_ = PERSON_PATH[0];
    std::size_t next_corner_ = 1;
    double time_ = 0.0;
    geometry_msgs::msg::Twist speed_;

    std::mt19937 random_{42};
    std::normal_distribution<double> noise_{0.0, 0.01};
    std::ofstream log_;
    rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr publisher_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscription_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SimulatorNode>());
    rclcpp::shutdown();
    return 0;
}
