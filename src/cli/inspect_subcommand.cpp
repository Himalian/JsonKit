module;

module jsonkit;
import :inspect;
import std;
import mcpplibs.cmdline;
import nlohmann.json;

import :utils;
using namespace mcpplibs::cmdline;

namespace jsonkit::cli {
namespace {

int inspect_cmd_action(const ParsedArgs &p) {
    using namespace jsonkit::inspect;
    constexpr FormatOptions defaultOpts{};
    FormatOptions options = {
      .max_depth =
        p.value_as<std::size_t>("depth").value_or(defaultOpts.max_depth),
      .indent_width = p.value_as<std::size_t>("indent-width")
                        .value_or(defaultOpts.indent_width),
      .max_items =
        p.value_as<std::size_t>("max-items").value_or(defaultOpts.max_items),
    };

    const InputTarget target = resolve_target(p);
    if (target.file_path == "-" && jsonkit::utils::is_stdin_tty()) {
        std::println(std::cerr, "jk: missing input file or stdin pipe");
        return 2;
    }

    const auto json = load_json_input(target.file_path);
    if (!json) {
        std::println(std::cerr, "{}", json.error());
        return 1;
    }

    const auto query = jsonkit::query::parse(target.query_expr);
    if (!query) {
        std::println(std::cerr, "jk: {}", query.error().message);
        return 1;
    }

    const auto ret = jsonkit::query::eval(*json, *query);
    if (!ret) {
        std::println(std::cerr, "jk: {}", ret.error().message);
        return 1;
    }

    if (target.file_path != "-") {
        std::println("Input file: {}", target.file_path);
    }
    jsonkit::inspect::print(*ret, options);
    return 0;
}
} // namespace

mcpplibs::cmdline::App inspect_subcommand() {
    auto app = mcpplibs::cmdline::App("inspect");
    (void)app.arg("file").help("input json file (or '-' for stdin)");
    (void)app.arg("query").help("node query expression (default: '.')");

    app.option("max-items")
      .help("max items to show")
      .value_name("number")
      .value_type<std::size_t>();
    app.option("depth")
      .short_name('d')
      .help("depth of json")
      .value_name("number")
      .value_type<std::size_t>();

    app.option("indent-width").value_name("number").value_type<std::size_t>();

    (void)app.action([](const mcpplibs::cmdline::ParsedArgs &p) {
        return inspect_cmd_action(p);
    });
    return app;
}
} // namespace jsonkit::cli
