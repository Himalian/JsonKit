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

UTest cli_inspect_file_with_query{
  "inspect file with query prints queried node only", [] {
    TempJsonFile tmp("jsonkit_test_query.json",
                     R"([{"name": "alpha"}, {"name": "beta"}])");
    auto res = run_cli({"inspect", tmp.path_str(), ".[0]"});
    expect(eq(res.exit_code, 0));
    expect(res.out.contains("Input file: "));
    expect(res.out.contains(R"(name: String ("alpha"))"));
    expect(!res.out.contains("Array [2 items]"));
}};

UTest cli_inspect_stdin_with_query{
  "inspect stdin with query omits Input file banner", [] {
    auto res = run_cli({"inspect", ".[1]"},
                       R"([{"name": "alpha"}, {"name": "beta"}])");
    expect(eq(res.exit_code, 0));
    expect(!res.out.contains("Input file:"));
    expect(res.out.contains(R"(name: String ("beta"))"));
}};

UTest cli_inspect_invalid_query{
  "inspect with invalid query returns 1 and writes error to stderr", [] {
    TempJsonFile tmp("jsonkit_test_bad_query.json", R"({"a": 1})");
    auto res = run_cli({"inspect", tmp.path_str(), "bad..query"});
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("invalid query expression"));
}};

UTest cli_inspect_missing_key{
  "inspect with missing key returns 1 and writes error to stderr", [] {
    auto res = run_cli({"inspect", ".missing"}, R"({"a": 1})");
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("missing"));
}};

UTest cli_inspect_invalid_json{
  "inspect with invalid json returns 1 without aborting", [] {
    auto res = run_cli({"inspect"}, "{not valid json");
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("invalid json"));
}};

UTest cli_inspect_missing_file{
  "inspect with nonexistent file returns 1 and writes error to stderr", [] {
    auto res = run_cli({"inspect", "/tmp/jsonkit_does_not_exist_12345.json"});
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("not found"));
}};
