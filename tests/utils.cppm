export module jsonkit.tests;
import std;
import mcpplibs.mtest;
import mcpplibs.os;
import mcpplibs.os.process;
using namespace mcpplibs::os;

export namespace jsonkit::tests {

namespace proc = mcpplibs::os::process;
struct CliResult {
    int exit_code = 0;
    std::string out;
    std::string err;
};

std::filesystem::path jk_binary() {
    if (const char *env_bin = std::getenv("MCPP_BIN_JK");
        env_bin != nullptr && *env_bin != '\0') {
        return std::filesystem::path(env_bin);
    }
    throw std::runtime_error("MCPP_BIN_JK is not set in test environment");
}

CliResult run_cli(std::initializer_list<std::string_view> user_args,
                  std::string_view stdin_data = {}) {
    proc::spawn_options opts;
    opts.program = jk_binary();
    opts.args.reserve(user_args.size());
    for (std::string_view arg : user_args) {
        opts.args.emplace_back(arg);
    }
    opts.in = proc::stdio::pipe;
    opts.out = proc::stdio::pipe;
    opts.err = proc::stdio::pipe;

    auto res = proc::run(std::move(opts), stdin_data);
    if (!res) {
        throw std::runtime_error("failed to spawn jk binary");
    }
    std::erase(res->out, '\r');
    std::erase(res->err, '\r');
    return CliResult{
      .exit_code = res->status.code,
      .out = std::move(res->out),
      .err = std::move(res->err),
    };
}

class TempJsonFile {
  public:
    TempJsonFile(std::string_view name, std::string_view content)
        : path_(std::filesystem::temp_directory_path() / name) {
        std::ofstream out(path_, std::ios::binary);
        out << content;
    }

    ~TempJsonFile() {
        std::error_code ec;
        std::filesystem::remove(path_, ec);
    }

    std::string path_str() const { return path_.string(); }

  private:
    std::filesystem::path path_;
};

} // namespace jsonkit::tests
