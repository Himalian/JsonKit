module;
#include <nlohmann/json.hpp>

module jsonkit;
import std;
import mcpplibs.cmdline;
import nlohmann.json;
import :utils;
import :cli;
import :query;
using namespace mcpplibs::cmdline;
namespace jsonkit::cli {
namespace {
int action(const ParsedArgs &p) {
    const InputTarget target = resolve_target(p);
    if (target.file_path == "-" && jsonkit::utils::is_stdin_tty()) {
        std::println(std::cerr, "jk: missing input file or stdin pipe");
        return 2;
    }

    const auto root_json = load_json_input(target.file_path);
    if (!root_json) {
        std::println(std::cerr, "{}", root_json.error());
        return 1;
    }

    const auto query = jsonkit::query::parse(target.query_expr);
    if (!query) {
        std::println(std::cerr, "jk: {}", query.error().message);
        return 1;
    }

    const auto result = jsonkit::query::eval(*root_json, *query);
    if (!result) {
        std::println(std::cerr, "jk: {}", result.error().message);
        return 1;
    }

    std::println("{}", result->dump());
    return 0;
}
} // namespace
App get_cmd() {
    auto app = App("get").description("get json node value");
    (void)app.arg("file").help("input json file (or '-' for stdin)");
    (void)app.arg("query").help("node query expression (default: '.')");
    (void)app.action([](const ParsedArgs &p) { return action(p); });
    return app;
}
} // namespace jsonkit::cli
