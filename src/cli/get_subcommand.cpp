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
    using namespace jsonkit::query::types;
    const auto json_path = p.positional_or(0, "-");
    const std::string raw_json = jsonkit::utils::read_raw_input(json_path);

    const nlohmann::json root_json = nlohmann::json::parse(raw_json);
    auto query = jsonkit::query::parse(p.positional_or(1, "."));
    jsonkit::query::types::Query res = query.value();

    auto result = jsonkit::query::eval(root_json, *query);

    std::println("{}", result->dump());
}
} // namespace
App get_cmd() {
    auto app = App("get").description("get json node value");
    (void)app.arg("file").help("input json file");
    (void)app.arg("node").help("node expression").required();
    (void)app.action([](const ParsedArgs &p) { action(p); });
    return app;
}
} // namespace jsonkit::cli
