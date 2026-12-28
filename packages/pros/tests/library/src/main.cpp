#include "main.h"
#include "bearing/bearing.hpp"

// Runs once when the program starts, before any competition mode.
void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "Hello from bearing");
}

// Runs while the robot is disabled by field control.
void disabled() {}

// Runs after initialize() when connected to field control, e.g. to choose an autonomous routine.
void competition_initialize() {}

// Runs during the autonomous period.
void autonomous() {}

// Runs during driver control.
void opcontrol() {
    static constexpr char message[] = {
#embed "static/message.txt"
    };
    pros::lcd::print(1, "%.2f %.*s", bearing::to(3.0, 4.0), static_cast<int>(sizeof(message)), message);
}
