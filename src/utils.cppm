module;

module jsonkit:utils;
import std;
import mcpplibs.os.terminal;

namespace jsonkit::utils {
struct ReadError {
    std::string message;
};

struct FileNotFoundError {
    std::string path;
    std::string message;
};

template <class... Ts> struct overloaded : Ts... {
    using Ts::operator()...;
};

std::expected<std::string, std::variant<FileNotFoundError, ReadError>>
read_file(std::string_view file_path) {
    const auto path = std::filesystem::path(file_path);
    if (!std::filesystem::exists(path)) {
        return std::unexpected<FileNotFoundError>(FileNotFoundError{
          path.string(),
          std::format("error: file {} not found", path.string())});
    }

    std::ifstream f_stream{path, std::ios::binary};
    if (!f_stream.is_open()) {
        return std::unexpected<ReadError>("");
    }

    const std::size_t size = std::filesystem::file_size(path);
    std::string out;
    out.resize_and_overwrite(
      size, [&](char *buf, std::size_t buf_size) -> std::size_t {
        f_stream.read(buf, buf_size);
        return static_cast<std::size_t>(f_stream.gcount());
    });
    return out;
}

std::expected<std::string, ReadError> read_from_stdin() {
    std::ostringstream out;
    out << std::cin.rdbuf();
    if (!out) {
        return std::unexpected<ReadError>(ReadError{});
    }
    return std::move(out).str();
}

/// @description check if the program receives input from stdin
bool has_stdin_input() {
    namespace term = mcpplibs::os::terminal;
    bool stdin_is_tty = term::interactive(term::stream::in);
    return !stdin_is_tty;
}

/// Reads raw JSON text from a file path or falls back to standard input.
std::string read_raw_input(std::optional<std::string_view> file_path) {
    if (file_path && !file_path->empty() && *file_path != "-") {
        const auto path = std::filesystem::path(*file_path);
        std::ifstream f_stream{path, std::ios::binary};
        if (!f_stream.is_open()) {
            throw std::runtime_error(
              std::format("failed to open file: {}",
                          std::filesystem::absolute(path).string()));
        }
        const std::size_t size = std::filesystem::file_size(path);
        std::string out;
        out.resize_and_overwrite(
          size, [&](char *buf, std::size_t buf_size) -> std::size_t {
            f_stream.read(buf, static_cast<std::streamsize>(buf_size));
            return static_cast<std::size_t>(f_stream.gcount());
        });
        return out;
    }
    // fallback to stdin
    std::ostringstream out;
    out << std::cin.rdbuf();
    return std::move(out).str();
}
} // namespace jsonkit::utils
