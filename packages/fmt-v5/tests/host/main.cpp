#include <fmt/args.h>
#include <fmt/format.h>

int main() {
    fmt::dynamic_format_arg_store<fmt::format_context> args;
    args.push_back(fmt::arg("value", 42));
    return fmt::vformat("{value}", args) == "42" &&
           fmt::format("{:.2f}", 1.25) == "1.25" ? 0 : 1;
}
