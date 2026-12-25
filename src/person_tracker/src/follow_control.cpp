#include "person_tracker/follow_control.hpp"

#include <algorithm>
#include <cmath>

namespace
{

const double KEEP_DISTANCE = 1.0;  // metres
const double MAX_FORWARD = 0.8;    // m/s
const double MAX_TURN = 1.0;       // rad/s
const double SEARCH_TURN = 0.5;    // rad/s

}  // namespace

Speed follow(const Point &person)
{
    const double distance = std::hypot(person.x, person.y);
    const double angle = std::atan2(person.y, person.x);  // 0 means straight ahead

    // Proportional control: the bigger the error, the stronger the reaction.
    Speed speed;
    speed.turn = std::clamp(1.5 * angle, -MAX_TURN, MAX_TURN);

    // cos(angle) is 1 straight ahead and 0 at the side, so the robot turns before it drives.
    // It never drives backwards, because nothing checks if the way behind it is free.
    const double wanted = 1.0 * (distance - KEEP_DISTANCE) * std::max(0.0, std::cos(angle));
    speed.forward = std::clamp(wanted, 0.0, MAX_FORWARD);
    return speed;
}

Speed search(const Point &last_seen)
{
    Speed speed;
    speed.turn = last_seen.y >= 0.0 ? SEARCH_TURN : -SEARCH_TURN;
    return speed;
}
