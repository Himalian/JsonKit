module;
module jsonkit;
import :inspect;

import std;
import mcpplibs.cmdline;
import nlohmann.json;
using namespace mcpplibs;

void action(const cmdline::ParsedArgs &p) {
    std::string file_path = p.positional(0);

    auto depth = p.value_as<std::size_t>("depth");
    auto max_keys = p.value_as<std::size_t>("max-keys");
    auto indent_width = p.value_as<std::size_t>("indent-width");
    jsonkit::inspect::FormatOptions options{};
    if (max_keys) {
        options.max_preview_keys = *max_keys;
    }
    if (depth) {
        options.max_depth = *depth;
    }
    if (indent_width) {
        options.indent_width = *indent_width;
    }
    std::ifstream i_file(file_path);
    if (!i_file.is_open()) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }

    auto parsed_json = nlohmann::json::parse(i_file);

    std::println("Input file: {}", file_path);
    jsonkit::inspect::print(parsed_json, options);
}
namespace jsonkit::cli {
int run(int argc, char *argv[]) {
    auto app = cmdline::App("jk")
                 .version("0.0.1")
                 .description("A json inspector")
                 .arg("file")
                 .required()
                 .help("Input JSON file")
                 .action([](const cmdline::ParsedArgs &p) { action(p); });

    app.option("depth")
      .short_name('d')
      .value_name("N")
      .value_type<std::size_t>()
      .help("Maximum nesting depth to expand (default: 1)");

    app.option("max-keys")
      .value_name("N")
      .value_type<std::size_t>()
      .help("Maximum keys/items to display per container (default: 4)");

    app.option("indent-width")
      .short_name('w')
      .value_name("N")
      .value_type<std::size_t>()
      .help("Spaces per indentation level (default: 2)");

    return app.run(argc, argv);
}
} // namespace jsonkit::cli
