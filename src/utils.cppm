module;

module jsonkit:utils;
import std;

namespace jsonkit::utils {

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
} // namespace jsonkit::utils
