#include "person_tracker/person_finder.hpp"

#include <cmath>
#include <cstddef>

namespace
{

const double MAX_GAP = 0.25;          // a larger gap starts a new group
const double MIN_WIDTH = 0.10;
const double MAX_WIDTH = 0.70;
const double MAX_START_DISTANCE = 3.0;  // a new person must be at most this far away
const double MAX_JUMP = 0.6;          // nobody moves further than this between two scans
const int FORGET_AFTER = 10;          // scans, which is 1 second at 10 scans per second

}  // namespace

double distance_between(const Point &a, const Point &b)
{
    return std::hypot(a.x - b.x, a.y - b.y);
}

std::vector<Point> scan_to_points(const std::vector<float> &distances, double first_angle,
                                  double angle_step, double max_range)
{
    std::vector<Point> points;
    for (std::size_t i = 0; i < distances.size(); ++i) {
        const double distance = distances[i];
        if (!std::isfinite(distance) || distance <= 0.0 || distance >= max_range) {
            continue;
        }
        const double angle = first_angle + i * angle_step;
        points.push_back({distance * std::cos(angle), distance * std::sin(angle)});
    }
    return points;
}

std::vector<Point> find_person_sized_things(const std::vector<Point> &points)
{
    std::vector<Point> found;
    std::size_t first = 0;  // where the current group starts

    for (std::size_t i = 0; i < points.size(); ++i) {
        const bool group_continues =
            i + 1 < points.size() && distance_between(points[i], points[i + 1]) <= MAX_GAP;
        if (group_continues) {
            continue;
        }

        const double width = distance_between(points[first], points[i]);
        if (width >= MIN_WIDTH && width <= MAX_WIDTH) {
            Point center;
            const double count = i - first + 1;
            for (std::size_t j = first; j <= i; ++j) {
                center.x += points[j].x / count;
                center.y += points[j].y / count;
            }
            found.push_back(center);
        }
        first = i + 1;
    }
    return found;
}

std::optional<Point> PersonFinder::update(const std::vector<Point> &candidates)
{
    // Someone we already know: take the candidate closest to where they were.
    // Someone new: take the candidate closest to the robot, which is at (0, 0).
    const Point expected = last_position_.value_or(Point{});
    double best_distance = last_position_ ? MAX_JUMP : MAX_START_DISTANCE;
    std::optional<Point> best;

    for (const Point &candidate : candidates) {
        const double distance = distance_between(candidate, expected);
        if (distance < best_distance) {
            best_distance = distance;
            best = candidate;
        }
    }

    if (best) {
        last_position_ = best;
        missed_scans_ = 0;
    } else if (++missed_scans_ >= FORGET_AFTER) {
        last_position_.reset();  // lost for too long, so look for someone new
    }
    return best;
}
