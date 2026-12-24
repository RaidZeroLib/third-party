#include "main.h"
#include "v5gdb/v5gdb.h"

void initialize() {
    v5gdb::install({.stop_motors_on_break = true});
}
void disabled() {}
void competition_initialize() {}
void autonomous() {}
void opcontrol() {}
