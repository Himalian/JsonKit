import std;
import mcpplibs.mtest;

import jsonkit;
import nlohmann.json;

using mcpplibs::mtest::eq;
using mcpplibs::mtest::expect;
using mcpplibs::mtest::fatal;
using mcpplibs::mtest::UTest;

UTest test_eval_key_and_index{"eval key and index path: .b[1]", []() {
    constexpr std::string_view raw_expr = ".b[1]";
    constexpr std::string_view raw_json = R"({"a": 1, "b": [1, 2, 3]})";

    const auto root = nlohmann::json::parse(raw_json);
    const auto parsed = jsonkit::query::parse(raw_expr);
    expect(fatal(parsed.has_value()));

    const auto &path = parsed.value();
    const auto evaluated = jsonkit::query::eval(root, path);
    expect(fatal(evaluated.has_value()));

    const auto target = evaluated.value();
    expect(fatal(target != nullptr));
    expect(eq(target.dump(), "2"));
}};
