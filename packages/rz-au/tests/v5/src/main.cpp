#include "main.h"

#include "au/au.hh"
#include "au/units/meters.hh"

void opcontrol() {
    pros::lcd::print(0, "%f", au::meters(1.5).in(au::meters));
}
