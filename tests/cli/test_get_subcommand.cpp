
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
