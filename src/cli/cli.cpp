module;
module jsonkit;
import :inspect;

import std;
import mcpplibs.cmdline;
import nlohmann.json;
using namespace mcpplibs;

/// Reads raw JSON text from a file path or falls back to standard input.
std::string read_raw_input(std::optional<std::string_view> file_path) {
    if (file_path && !file_path->empty() && *file_path != "-") {
        std::ifstream f_stream{std::filesystem::path(*file_path)};
        if (!f_stream.is_open()) {
            throw std::runtime_error(std::format(
              "failed to open file: {}",
              std::filesystem::absolute(std::filesystem::path(*file_path))));
        }
        std::ostringstream out;
        out << f_stream.rdbuf();
        return out.str();
    }
    // fallback to stdin
    std::ostringstream out;
    out << std::cin.rdbuf();
    return out.str();
}

void action(const cmdline::ParsedArgs &p) {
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

    std::string input_json = read_raw_input(file_path);

    auto parsed_json = nlohmann::json::parse(input_json);

    if (file_path != "-") {
        std::println("Input file: {}", file_path);
    }
    jsonkit::inspect::print(parsed_json, options);
}
namespace jsonkit::cli {
int run(int argc, char *argv[]) {
    auto app = cmdline::App("jk")
                 .version("0.0.1")
                 .description("A json inspector")
                 .action([](const cmdline::ParsedArgs &p) { action(p); });

    app.arg("file").help("Input JSON file (defaults to stdin)");

    app.option("depth")
      .short_name('d')
      .value_name("N")
      .value_type<std::size_t>()
      .help("Maximum nesting depth to expand (default: 1)");

    app.option("max-items")
      .value_name("N")
      .value_type<std::size_t>()
      .help("Maximum keys/items to display per container (default: 4)");

    app.option("indent-width")
      .short_name('w')
      .value_name("N")
      .value_type<std::size_t>()
      .help("Spaces per indentation level (default: 2)");

    app.option("file").short_name('f').value_name("PATH").takes_value().help(
      "Input JSON file path (use '-' or omit for stdin)");

    return app.run(argc, argv);
}
} // namespace jsonkit::cli
