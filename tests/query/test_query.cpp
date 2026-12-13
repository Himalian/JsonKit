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

UTest test_eval_root_query{"eval root query '.' returns root node", []() {
    const auto root = nlohmann::json::parse(R"({"a": 1})");
    const auto parsed = jsonkit::query::parse(".");
    expect(fatal(parsed.has_value()));

    const auto evaluated = jsonkit::query::eval(root, *parsed);
    expect(fatal(evaluated.has_value()));
    expect(eq(evaluated->dump(), R"({"a":1})"));
}};

UTest test_eval_missing_key{"eval missing key returns EvalError", []() {
    const auto root = nlohmann::json::parse(R"({"a": 1})");
    const auto parsed = jsonkit::query::parse(".missing");
    expect(fatal(parsed.has_value()));

    const auto evaluated = jsonkit::query::eval(root, *parsed);
    expect(fatal(!evaluated.has_value()));
    expect(eq(evaluated.error().segment_index, std::size_t{0}));
    expect(evaluated.error().message.contains("missing"));
}};

UTest test_eval_index_on_non_array{"eval index on non-array returns EvalError",
                                   []() {
    const auto root =
      nlohmann::json::parse(R"({"obj": {}, "str": "hi", "num": 42})");

    for (std::string_view expr : {".obj[0]", ".str[0]", ".num[0]"}) {
        const auto parsed = jsonkit::query::parse(expr);
        expect(fatal(parsed.has_value()));

        const auto evaluated = jsonkit::query::eval(root, *parsed);
        expect(fatal(!evaluated.has_value()));
        expect(eq(evaluated.error().segment_index, std::size_t{1}));
    }
}};

UTest test_eval_index_out_of_bounds{
  "eval array index out of bounds returns EvalError", []() {
    const auto root = nlohmann::json::parse(R"({"b": [1, 2, 3]})");
    const auto parsed = jsonkit::query::parse(".b[5]");
    expect(fatal(parsed.has_value()));

    const auto evaluated = jsonkit::query::eval(root, *parsed);
    expect(fatal(!evaluated.has_value()));
    expect(eq(evaluated.error().segment_index, std::size_t{1}));
    expect(evaluated.error().message.contains("out of bounds"));
}};
