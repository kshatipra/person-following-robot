#pragma once

#include "person_tracker/person_finder.hpp"

struct Speed
{
    double forward = 0.0;  // m/s
    double turn = 0.0;     // rad/s, positive is to the left
};

// Drives towards the person and stops 1 metre in front of them.
Speed follow(const Point &person);

// The person is gone: do not drive, only turn to the side where they were last seen.
Speed search(const Point &last_seen);
