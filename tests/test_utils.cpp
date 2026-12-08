module jsonkit;

import jsonkit.tests;
import :utils;

import std;
import mcpplibs.mtest;
using namespace mcpplibs::mtest;

const auto test_json_file = jsonkit::tests::TempJsonFile(
  "example.json", R"("{"Hello": ["from", "jsonkit"]})");

UTest test_read_from_file{"read input from file", []() {
    constexpr std::string_view expect_output =
      R"("{"Hello": ["from", "jsonkit"]})";
    const auto output = jsonkit::utils::read_file(test_json_file.path_str());
    expect(eq(output, expect_output));
}};
UTest test_return_FileNotFoundError{"return FileNotFoundError", []() {
    const auto output =
      jsonkit::utils::read_file(test_json_file.path_str() + "4");
    expect(fatal(!output.has_value()));
    const auto *err =
      std::get_if<jsonkit::utils::FileNotFoundError>(&output.error());
    expect(fatal(err != nullptr));
    expect(contains(err->message, "not found"));
    expect(eq(err->path, test_json_file.path_str() + "4"));
}};
