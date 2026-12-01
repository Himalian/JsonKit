// CLI routing, default subcommand fallback, and error-handling tests.
#include <cstdio>
#include <unistd.h>

import std;
import jsonkit;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

struct CliResult {
    int exit_code = 0;
    std::string out;
    std::string err;
};

CliResult run_cli(std::initializer_list<std::string_view> user_args) {
    std::vector<std::string> storage;
    storage.reserve(user_args.size() + 1);
    storage.emplace_back("jk");
    for (std::string_view arg : user_args) {
        storage.emplace_back(arg);
    }

    std::vector<char *> argv;
    argv.reserve(storage.size());
    for (std::string &arg : storage) {
        argv.push_back(arg.data());
    }

    std::fflush(stdout);
    int pipefd[2]{-1, -1};
    int saved_stdout = -1;
    const bool capturing_stdout =
      (::pipe(pipefd) == 0) && ((saved_stdout = ::dup(STDOUT_FILENO)) != -1);
    if (capturing_stdout) {
        ::dup2(pipefd[1], STDOUT_FILENO);
        ::close(pipefd[1]);
        pipefd[1] = -1;
    }

    std::ostringstream err_stream;
    std::streambuf *old_cerr = std::cerr.rdbuf(err_stream.rdbuf());
    int code = 0;

    auto restore_streams = [&] {
        std::cerr.rdbuf(old_cerr);
        if (capturing_stdout) {
            std::fflush(stdout);
            ::dup2(saved_stdout, STDOUT_FILENO);
            ::close(saved_stdout);
            saved_stdout = -1;
        }
    };

    try {
        code = jsonkit::cli::run(static_cast<int>(argv.size()), argv.data());
    } catch (...) {
        restore_streams();
        if (pipefd[0] != -1) {
            ::close(pipefd[0]);
        }
        throw;
    }
    restore_streams();

    std::string captured_out;
    if (capturing_stdout) {
        char buf[512];
        ssize_t n = 0;
        while ((n = ::read(pipefd[0], buf, sizeof(buf))) > 0) {
            captured_out.append(buf, static_cast<std::size_t>(n));
        }
        ::close(pipefd[0]);
    }

    return CliResult{.exit_code = code,
                     .out = std::move(captured_out),
                     .err = err_stream.str()};
}

class TempJsonFile {
  public:
    TempJsonFile(std::string_view name, std::string_view content)
        : path_(std::filesystem::temp_directory_path() / name) {
        std::ofstream out(path_);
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

} // namespace

UTest cli_root_help{"root --help exits with 0", [] {
    auto res = run_cli({"--help"});
    expect(eq(res.exit_code, 0));
    expect(res.out.contains("SUBCOMMANDS:"));
}};

UTest cli_inspect_help{"inspect --help exits with 0", [] {
    auto res = run_cli({"inspect", "--help"});
    expect(eq(res.exit_code, 0));
    expect(res.out.contains("jk inspect"));
}};

UTest cli_explicit_inspect{"explicit inspect subcommand with -d exits with 0",
                           [] {
    TempJsonFile tmp("jsonkit_test_explicit.json",
                     R"({"a": 1, "b": {"c": "hello"}})");
    auto res = run_cli({"inspect", tmp.path_str(), "-d", "2"});
    expect(eq(res.exit_code, 0));
    expect(res.out.contains(R"(c: String ("hello"))"));
}};

UTest cli_default_fallback{
  "omitting subcommand falls back to inspect with options", [] {
    TempJsonFile tmp("jsonkit_test_fallback.json",
                     R"({"a": 1, "b": {"c": "hello"}})");
    auto res = run_cli({tmp.path_str(), "-d", "2"});
    expect(eq(res.exit_code, 0));
    expect(res.out.contains(R"(c: String ("hello"))"));
}};

UTest cli_explicit_unknown_option{
  "inspect with unknown option returns 2 and prints jk inspect help hint", [] {
    auto res = run_cli({"inspect", "--bad"});
    expect(eq(res.exit_code, 2));
    expect(res.err.contains("jk: unknown option: --bad"));
    expect(res.err.contains("jk: see 'jk inspect --help'"));
}};

UTest cli_explicit_invalid_depth{
  "inspect with invalid -d value returns 2 and prints jk inspect help hint",
  [] {
    auto res = run_cli({"inspect", "-d", "abc"});
    expect(eq(res.exit_code, 2));
    expect(res.err.contains("jk: option -d takes"));
    expect(res.err.contains("jk: see 'jk inspect --help'"));
}};

UTest cli_fallback_unknown_option{
  "unknown option without subcommand returns 2 and prints jk prefix", [] {
    auto res = run_cli({"--bad"});
    expect(eq(res.exit_code, 2));
    expect(res.err.contains("jk: unknown option: --bad"));
    expect(res.err.contains("jk: see 'jk --help'"));
    expect(!res.err.contains("inspect: "));
}};
