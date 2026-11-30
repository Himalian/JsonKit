module;

module jsonkit;
import :inspect;
import std;
import mcpplibs.cmdline;

import :utils;
using namespace mcpplibs::cmdline;

namespace jsonkit::cli {
void inspect_cmd(const ParsedArgs &p) {
    auto depth = p.value_as<std::size_t>("depth");
    auto max_items = p.value_as<std::size_t>("max-items");
    auto indent_width = p.value_as<std::size_t>("indent-width");
    jsonkit::inspect::FormatOptions options{};
    if (max_items) {
        options.max_items = *max_items;
    }
    if (depth) {
        options.max_depth = *depth;
    }
    if (indent_width) {
        options.indent_width = *indent_width;
    }

    std::string file_path =
      std::string{p.value("file").value_or(p.positional_or(0, "-"))};

    std::string input_json = jsonkit::utils::read_raw_input(file_path);

    auto parsed_json = nlohmann::json::parse(input_json);

    if (file_path != "-") {
        std::println("Input file: {}", file_path);
    }
    jsonkit::inspect::print(parsed_json, options);
}
} // namespace jsonkit::cli
