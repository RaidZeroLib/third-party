#pragma once

#include <cmath>

namespace {{identifier}} {

inline double seconds_in_minute(unsigned milliseconds) { return std::fmod(milliseconds / 1000.0, 60.0); }

// Seconds into the current minute of program uptime.
double seconds_in_minute();

}  // namespace {{identifier}}
