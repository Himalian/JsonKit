module;
module jsonkit;
import std;
import mcpplibs.cmdline;
import nlohmann.json;
using namespace mcpplibs;

std::string getFileContext(const std::string &file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void action(const cmdline::ParsedArgs &p) {
    std::string file_path = p.positional(0);
    std::println("Input file: {}", file_path);
    std::println("{}",
                 nlohmann::json::parse(getFileContext(file_path)).dump(2));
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
