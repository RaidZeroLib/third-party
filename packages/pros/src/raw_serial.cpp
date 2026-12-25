// Makes the user serial port carry exactly the bytes a program reads and writes.
//
// PROS prints a banner, wraps output in COBS frames and acts on input starting with "pR". These corrupt other protocols.
// Call pros::c::serctl(SERCTL_ENABLE_COBS, nullptr) in initialize() to restore the frames.

#include <cstdint>

#include "pros/apix.h"

// The kernel exports these but doesn't declare them in its headers.
extern "C" {
std::int32_t vexSerialReadChar(std::uint32_t channel);
bool inp_buffer_post(std::uint8_t byte);
}

namespace {

constexpr std::uint32_t USER_CHANNEL = 1;

// Replaces the kernel's serial daemon, without its banner and commands.
void read_serial(void*) {
    while (true) {
        const std::int32_t byte = vexSerialReadChar(USER_CHANNEL);
        if (byte < 0) {
            pros::c::task_delay(1);
        } else {
            inp_buffer_post(static_cast<std::uint8_t>(byte));
        }
    }
}

// The kernel creates its daemon at priority 102. The scheduler starts later, so the daemon hasn't run yet.
[[gnu::constructor(103)]] void use_raw_serial() {
    pros::c::serctl(SERCTL_DISABLE_COBS, nullptr);
    if (pros::task_t daemon = pros::c::task_get_by_name("Serial Daemon (PROS)")) {
        pros::c::task_delete(daemon);
        pros::c::task_create(read_serial, nullptr, TASK_PRIORITY_MIN + 1, TASK_STACK_DEPTH_MIN, "Raw serial input");
    }
}

}  // namespace
