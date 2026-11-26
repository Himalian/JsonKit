module;
module jsonkit;
import :output;

import std;
import mcpplibs.cmdline;
import nlohmann.json;
using namespace mcpplibs;

void action(const cmdline::ParsedArgs &p) {
    std::string file_path = p.positional(0);
    std::ifstream i_file(file_path);
    if (!i_file.is_open()) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }

    auto parsed_json = nlohmann::json::parse(i_file);

    std::println("Input file: {}", file_path);
	jsonkit::output::print(parsed_json);

    // std::println("{}", parsed_json.dump(2));
}
namespace jsonkit::cli {
int run(int argc, char *argv[]) {
    auto app = cmdline::App("jk")
                 .version("0.0.1")
                 .description("Json Kit")
                 .arg("file")
                 .required()
                 .help("input json file")
                 .action([](const cmdline::ParsedArgs &p) { action(p); });

    return app.run(argc, argv);
}
} // namespace jsonkit::cli
