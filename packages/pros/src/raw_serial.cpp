/**
 * Provides raw serial communication over the V5 user port.
 *
 * Disables COBS framing and replaces the PROS serial daemon to prevent its startup banner and "pR" commands from
 * interfering with user protocols.
 *
 * Call pros::c::serctl(SERCTL_ENABLE_COBS, nullptr) in initialize() to restore output framing.
 */

#include <cstdint>

#include "pros/apix.h"

extern "C" {
std::int32_t vexSerialReadChar(std::uint32_t channel);
bool inp_buffer_post(std::uint8_t byte);
}

namespace {

constexpr std::uint32_t USER_CHANNEL = 1;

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

// Runs after PROS initializes at priority 102, before the scheduler starts.
[[gnu::constructor(103)]] void use_raw_serial() {
    pros::c::serctl(SERCTL_DISABLE_COBS, nullptr);
    if (pros::task_t daemon = pros::c::task_get_by_name("Serial Daemon (PROS)")) {
        pros::c::task_delete(daemon);
        pros::c::task_create(read_serial, nullptr, TASK_PRIORITY_MIN + 1, TASK_STACK_DEPTH_MIN, "Raw serial input");
    }
}

}  // namespace
