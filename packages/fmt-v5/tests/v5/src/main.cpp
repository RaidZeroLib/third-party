#include "main.h"

#include <fmt/args.h>
#include <fmt/format.h>

void opcontrol() {
    fmt::dynamic_format_arg_store<fmt::format_context> args;
    args.push_back(fmt::arg("value", 42));
    fmt::print("{} {:.2f}\n", fmt::vformat("{value}", args), 1.25);
}
