module;
module jsonkit;

import std;
import mcpplibs.cmdline;
import :cli;

using namespace mcpplibs;

namespace {

bool is_known_subcommand(std::string_view token) {
    return token == "inspect" || token == "get" || token == "compress";
}

} // namespace

namespace jsonkit::cli {
int run(int argc, char *argv[]) {
    auto app =
      cmdline::App("jk").version("0.0.1").description("A json inspector");

    (void)app.subcommand(jsonkit::cli::inspect_subcommand())
      .subcommand(jsonkit::cli::get_cmd())
      .subcommand(jsonkit::cli::compress_subcommand());

    auto result = app.parse(argc, argv);

    if (!result && !result.error().is_error()) {
        return 0;
    }
    if (result && result->has_subcommand()) {
        return app.run(*result);
    }
    if (!result && argc >= 2 && is_known_subcommand(argv[1])) {
        std::println(std::cerr, "jk: {}", result.error().message);
        std::println(std::cerr, "jk: see 'jk {} --help'", argv[1]);
        return 2;
    }

    // If no subcommand is specified, route through root app to `inspect` by
    // default.
    cmdline::Argv fallback_args;
    fallback_args.reserve(static_cast<std::size_t>(argc) + 1);
    fallback_args.emplace_back(argc > 0 ? argv[0] : "jk");
    fallback_args.emplace_back("inspect");
    for (int i = 1; i < argc; ++i) {
        fallback_args.emplace_back(argv[i]);
    }
    return app.run(fallback_args);
}
} // namespace jsonkit::cli
