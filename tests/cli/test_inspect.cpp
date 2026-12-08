// Cross-platform CLI routing, default subcommand fallback, and error-handling
// tests.
module jsonkit;
import std;
import mcpplibs.mtest;
import mcpplibs.os.process;
import jsonkit.tests;

using namespace mcpplibs::mtest;
using namespace jsonkit::tests;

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
