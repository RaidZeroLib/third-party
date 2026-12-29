#include "main.h"

#include "au/au.hh"
#include "au/units/meters.hh"
#include "au/units/seconds.hh"

void opcontrol() {
    constexpr auto speed = au::meters(10.0) / au::seconds(4.0);
    static_assert(speed.in(au::meters / au::second) == 2.5);
}
