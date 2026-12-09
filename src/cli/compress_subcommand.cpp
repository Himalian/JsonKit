module;

module jsonkit;

import :cli;
import :utils;
import mcpplibs.cmdline;
import std;
import nlohmann.json;

namespace jsonkit::cli {
using namespace mcpplibs::cmdline;
using namespace jsonkit::utils;
using jsonkit::utils::overloaded;
namespace {
int action(const ParsedArgs &p) {
    std::string file_path = p.positional_or(0, "");
    const auto res = read_file(file_path);
    if (res) {
        const auto json = nlohmann::json::parse(*res);
        std::println("{}", json.dump());
    } else {
        std::visit(overloaded{[](const FileNotFoundError &err) {
            std::println("{}", err.message);
            return 1;
        },
                              [](const ReadError &err) {
            std::println("{}", err.message);
            return 1;
        }},
                   res.error());
    }

    return 0;
}
} // namespace
App compress_subcommand() {
    auto app = App("compress").option("file").action([](const ParsedArgs &p) {
        return action(p);
    });
    return app;
}
} // namespace jsonkit::cli
