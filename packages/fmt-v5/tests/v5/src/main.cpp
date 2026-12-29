#include "main.h"

#include <fmt/args.h>
#include <fmt/format.h>

static_assert(FMT_HEADER_ONLY == 1);

void opcontrol() {
    fmt::dynamic_format_arg_store<fmt::format_context> args;
    args.push_back(fmt::arg("value", 42));
    fmt::print("{} {}\n", fmt::vformat("{value}", args), fmt::format("{:.2f}", 1.25));
}
