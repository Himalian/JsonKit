module;
module jsonkit;

import std;
import mcpplibs.cmdline;
import nlohmann.json;

import :utils;
import :cli;
import :inspect;
using namespace mcpplibs;

void root_cmd_action(const cmdline::ParsedArgs &p) {
    if (!p.has_subcommand()) {
        jsonkit::cli::inspect_subcommand().run(p);
    }
}
namespace jsonkit::cli {
int run(int argc, char *argv[]) {
    auto app =
      cmdline::App("jk")
        .version("0.0.1")
        .description("A json inspector")
        .action([](const cmdline::ParsedArgs &p) { root_cmd_action(p); });

    (void)app.subcommand(jsonkit::cli::inspect_subcommand())
      .subcommand(jsonkit::cli::get_cmd())
      .subcommand(jsonkit::cli::compress_subcommand());

    auto result = app.parse(argc, argv);

    if (!result && !result.error().is_error()) {
        return 0;
    }
    if (result && result->has_subcommand()) {
        return app.run(argc, argv);
    }
    // if no subcommands specified, run inspect by default.
    return jsonkit::cli::inspect_subcommand().run(argc, argv);
}
} // namespace jsonkit::cli
