#pragma once

#include <optional>
#include <vector>

// Everything here is seen from the robot: x points forward, y to the left, in metres.
struct Point
{
    double x = 0.0;
    double y = 0.0;
};

double distance_between(const Point &a, const Point &b);

// Turns a LiDAR scan (one distance per beam) into points. Empty beams are left out.
std::vector<Point> scan_to_points(const std::vector<float> &distances, double first_angle,
                                  double angle_step, double max_range);

// Groups neighbouring points and returns the centre of every group as wide as a person.
std::vector<Point> find_person_sized_things(const std::vector<Point> &points);

// Remembers one person from scan to scan.
class PersonFinder
{
public:
    // Returns the person's position, or nothing when the person is not visible.
    std::optional<Point> update(const std::vector<Point> &candidates);

private:
    std::optional<Point> last_position_;
    int missed_scans_ = 0;
};
