
module jsonkit;
import std;
import :cli;
import jsonkit.tests;
import mcpplibs.mtest;
import mcpplibs.os;

using mcpplibs::mtest::eq;
using mcpplibs::mtest::expect;
using mcpplibs::mtest::fatal;
using mcpplibs::mtest::nothrow;
using mcpplibs::mtest::throws;
using mcpplibs::mtest::UTest;

auto json = jsonkit::tests::TempJsonFile(
  "file.json", R"({"a": 1, "b": {"c": "3"}, "d": [1,2,3]})");

UTest test_smoke{"can be an internal module and import private components",
                 []() {
    expect(eq(1 + 1, 2));

    auto result = jsonkit::tests::run_cli({"get", json.path_str(), ".a"});
    expect(eq(result.exit_code, 0));
    expect(eq(result.out, "1\n"));
}};

UTest test_get_stdin_with_query{"get from stdin with query expression", []() {
    auto result = jsonkit::tests::run_cli(
      {"get", ".b.c"}, R"({"a": 1, "b": {"c": "3"}, "d": [1,2,3]})");
    expect(eq(result.exit_code, 0));
    expect(eq(result.out, "\"3\"\n"));
}};

UTest test_get_stdin_default_root{
  "get from stdin omitting query defaults to root", []() {
    auto result = jsonkit::tests::run_cli({"get"}, R"({"a": 1})");
    expect(eq(result.exit_code, 0));
    expect(eq(result.out,
              R"({"a":1})"
              "\n"));
}};

UTest test_get_invalid_query{"get with invalid query returns 1", []() {
    auto result =
      jsonkit::tests::run_cli({"get", json.path_str(), "bad..expr"});
    expect(eq(result.exit_code, 1));
    expect(result.err.contains("invalid query expression"));
}};

UTest test_get_missing_key{"get with missing key returns 1", []() {
    auto result = jsonkit::tests::run_cli({"get", ".missing"}, R"({"a": 1})");
    expect(eq(result.exit_code, 1));
    expect(result.err.contains("missing"));
}};

UTest test_get_missing_file{"get with nonexistent file returns 1", []() {
    auto result = jsonkit::tests::run_cli(
      {"get", "/tmp/jsonkit_missing_get_12345.json", ".a"});
    expect(eq(result.exit_code, 1));
    expect(result.err.contains("not found"));
}};
