module;
module jsonkit;

import std;
import mcpplibs.cmdline;
import nlohmann.json;
import :cli;
import :utils;

using namespace mcpplibs;

namespace {

bool is_known_subcommand(std::string_view token) {
    return token == "inspect" || token == "get" || token == "compress";
}

} // namespace

namespace jsonkit::cli {

bool looks_like_query(std::string_view arg) {
    if (!arg.starts_with('.')) {
        return false;
    }
    if (arg.starts_with("./") || arg.starts_with("../")
        || arg.starts_with(".\\") || arg.starts_with("..\\")) {
        return false;
    }
    std::error_code ec;
    return !std::filesystem::exists(std::filesystem::path(arg), ec);
}

InputTarget resolve_target(const ParsedArgs &p) {
    if (auto opt_file = p.value("file"); opt_file && !opt_file->empty()) {
        const auto pos0 = p.positional(0);
        return InputTarget{
          .file_path = std::string{*opt_file},
          .query_expr = pos0.empty() ? std::string{"."} : std::string{pos0},
        };
    }

    const auto pos0 = p.positional(0);
    const auto pos1 = p.positional(1);

    if (!pos0.empty() && !pos1.empty()) {
        return InputTarget{
          .file_path = std::string{pos0},
          .query_expr = std::string{pos1},
        };
    }
    if (!pos0.empty()) {
        if (pos0 == "-") {
            return InputTarget{.file_path = "-", .query_expr = "."};
        }
        if (looks_like_query(pos0)) {
            return InputTarget{
              .file_path = "-",
              .query_expr = std::string{pos0},
            };
        }
        return InputTarget{
          .file_path = std::string{pos0},
          .query_expr = ".",
        };
    }
    return InputTarget{.file_path = "-", .query_expr = "."};
}

std::expected<nlohmann::json, std::string>
load_json_input(std::string_view file_path) {
    using jsonkit::utils::FileNotFoundError;
    using jsonkit::utils::overloaded;
    using jsonkit::utils::ReadError;

    const auto raw = jsonkit::utils::read_input(file_path);
    if (!raw) {
        std::string msg = std::visit(
          overloaded{
            [](const FileNotFoundError &err) { return err.message; },
            [](const ReadError &err) { return err.message; },
          },
          raw.error());
        return std::unexpected(std::move(msg));
    }

    try {
        return nlohmann::json::parse(*raw);
    } catch (const nlohmann::json::parse_error &err) {
        return std::unexpected(std::format("jk: invalid json: {}", err.what()));
    }
}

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
