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
    std::error_code ec;
    if (!std::filesystem::exists(path, ec) || ec) {
        return std::unexpected<FileNotFoundError>(FileNotFoundError{
          path.string(),
          std::format("error: file {} not found", path.string())});
    }
    if (std::filesystem::is_directory(path, ec) && !ec) {
        return std::unexpected<ReadError>(
          ReadError{std::format("error: {} is a directory", path.string())});
    }

    std::ifstream f_stream{path, std::ios::binary};
    if (!f_stream.is_open()) {
        return std::unexpected<ReadError>(ReadError{
          std::format("error: failed to open file {}", path.string())});
    }

    const std::size_t size = std::filesystem::file_size(path, ec);
    if (ec) {
        std::ostringstream out;
        out << f_stream.rdbuf();
        if (f_stream.bad()) {
            return std::unexpected<ReadError>(ReadError{
              std::format("error: failed to read file {}", path.string())});
        }
        return std::move(out).str();
    }

    std::string out;
    out.resize_and_overwrite(
      size, [&](char *buf, std::size_t buf_size) -> std::size_t {
        f_stream.read(buf, static_cast<std::streamsize>(buf_size));
        return static_cast<std::size_t>(f_stream.gcount());
    });
    if (f_stream.bad()) {
        return std::unexpected<ReadError>(ReadError{
          std::format("error: failed to read file {}", path.string())});
    }
    return out;
}

std::expected<std::string, ReadError> read_from_stdin() {
    std::ostringstream out;
    out << std::cin.rdbuf();
    if (std::cin.bad() || !out) {
        return std::unexpected<ReadError>(
          ReadError{"error: failed to read from stdin"});
    }
    return std::move(out).str();
}

/// Reads raw text from a file path, or from stdin when file_path is empty or "-".
std::expected<std::string, std::variant<FileNotFoundError, ReadError>>
read_input(std::string_view file_path) {
    if (file_path.empty() || file_path == "-") {
        auto stdin_res = read_from_stdin();
        if (!stdin_res) {
            return std::unexpected(
              std::variant<FileNotFoundError, ReadError>{stdin_res.error()});
        }
        return std::move(*stdin_res);
    }
    return read_file(file_path);
}

/// Returns true when stdin is connected to an interactive terminal (TTY).
bool is_stdin_tty() {
    namespace term = mcpplibs::os::terminal;
    return term::interactive(term::stream::in);
}

/// @description check if the program receives input from stdin
bool has_stdin_input() { return !is_stdin_tty(); }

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
