// Cross-platform CLI routing, default subcommand fallback, and error-handling
// tests.
import std;
import mcpplibs.mtest;
import mcpplibs.os.process;

using namespace mcpplibs::mtest;
namespace proc = mcpplibs::os::process;

namespace {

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

UTest cli_stdin_pipe{"stdin pipe input works without file argument", [] {
    auto res = run_cli({"--max-items", "2"}, R"([1, 2, 3])");
    expect(eq(res.exit_code, 0));
    expect(res.out.contains("Array [3 items]"));
    expect(res.out.contains("... (+1 more)"));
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
