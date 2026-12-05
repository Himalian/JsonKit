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
void action(const ParsedArgs &p) {

    auto file_path = p.positional(0);
    auto expr = p.positional(1);

    std::string raw_json = jsonkit::utils::read_raw_input(file_path);
    auto parsed_json = nlohmann::json::parse(raw_json);
}
} // namespace
App get_cmd() {
    auto app = App("get").description("get json node value");
    // (void)app.arg("file").help("input json file").required();
    (void)app.arg("node").help("node expression");
    (void)app.action([](const ParsedArgs &p) {
        using namespace jsonkit::query::types;
        auto query = jsonkit::query::parse(p.positional_or(0, ".[1].args"));
        jsonkit::query::types::Query res = query.value();
        for (const auto seg : res) {
            if (const auto *idx = std::get_if<IndexSegment>(&seg)) {
                std::println("{}", idx->index);
            }
            if (const auto *idx = std::get_if<KeySegment>(&seg)) {
                std::println("{}", idx->key);
            }
        }
    });
    return app;
}
} // namespace jsonkit::cli
