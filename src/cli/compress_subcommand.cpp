module;

module jsonkit;

import :cli;
import :utils;
import mcpplibs.cmdline;
import std;
import nlohmann.json;

namespace jsonkit::cli {
using namespace mcpplibs::cmdline;
namespace {
int action(const ParsedArgs &p) {
    const std::string file_path = std::string{p.positional_or(0, "-")};
    if (file_path == "-" && jsonkit::utils::is_stdin_tty()) {
        std::println(std::cerr, "jk: missing input file or stdin pipe");
        return 2;
    }

    const auto json = load_json_input(file_path);
    if (!json) {
        std::println(std::cerr, "{}", json.error());
        return 1;
    }

    std::println("{}", json->dump());
    return 0;
}
} // namespace
App compress_subcommand() {
    auto app = App("compress").description("compress json into compact form");
    (void)app.arg("file").help("input json file (or '-' for stdin)");
    (void)app.action([](const ParsedArgs &p) { return action(p); });
    return app;
}
} // namespace jsonkit::cli
