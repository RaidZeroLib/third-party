#include "{{name}}/{{name}}.hpp"
#include "pros/rtos.hpp"

namespace {{identifier}} {

double seconds_in_minute() { return seconds_in_minute(pros::millis()); }

}  // namespace {{identifier}}
