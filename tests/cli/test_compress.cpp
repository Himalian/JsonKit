module jsonkit;
import std;
import mcpplibs.mtest;
import jsonkit.tests;

using namespace mcpplibs::mtest;
using namespace jsonkit::tests;

UTest test_compress_file{"compress formats json file into compact single line",
                         []() {
    TempJsonFile tmp("jsonkit_test_compress.json",
                     "{\n  \"a\": 1,\n  \"b\": [\n    2,\n    3\n  ]\n}\n");
    auto res = run_cli({"compress", tmp.path_str()});
    expect(eq(res.exit_code, 0));
    expect(eq(res.out,
              R"({"a":1,"b":[2,3]})"
              "\n"));
}};

UTest test_compress_stdin{"compress reads json from stdin pipe", []() {
    auto res = run_cli({"compress"}, "{\n  \"hello\": \"world\"\n}\n");
    expect(eq(res.exit_code, 0));
    expect(eq(res.out,
              R"({"hello":"world"})"
              "\n"));
}};

UTest test_compress_missing_file{
  "compress with nonexistent file returns 1 and writes error to stderr", []() {
    auto res =
      run_cli({"compress", "/tmp/jsonkit_missing_compress_12345.json"});
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("not found"));
}};

UTest test_compress_invalid_json{
  "compress with invalid json returns 1 and writes error to stderr", []() {
    auto res = run_cli({"compress"}, "{bad json");
    expect(eq(res.exit_code, 1));
    expect(res.err.contains("invalid json"));
}};
