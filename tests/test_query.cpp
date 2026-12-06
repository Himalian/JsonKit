import std;

import jsonkit;

import mcpplibs.mtest;

// using namespace mcpplibs::mtest;
using mcpplibs::mtest::eq;
using mcpplibs::mtest::expect;
using mcpplibs::mtest::fatal;
using mcpplibs::mtest::UTest;
using namespace jsonkit;

UTest test_root_node{"root node . returns empty result", []() {
    std::string node = ".";
    auto parsed = query::parse(node);
    expect(parsed.has_value());
    query::types::Query res = parsed.value();
    expect(eq(res.size(), 0));
    auto empty_query = query::types::Query{};
    expect(eq(res, empty_query));
}};

UTest test_parse_index{"index expression only: .[2]", []() {
    std::string node = ".[2]";
    auto parsed = query::parse(node);
    expect(fatal(parsed.has_value()));

    const query::types::Query &res = parsed.value();
    expect(eq(res.size(), std::size_t{1}));
    if (res.size() != 1) {
        return;
    }

    const auto *idx = std::get_if<query::types::IndexSegment>(&res[0]);
    expect(fatal(idx != nullptr));
    expect(eq(idx->index, std::size_t{2}));
}};

UTest test_parse_key{"key expression only: .arguments", []() {
    std::string node = ".arguments";
    auto parsed = query::parse(node);

    expect(fatal(parsed.has_value()));

    const query::types::Query &res = parsed.value();

    const auto *idx = std::get_if<query::types::KeySegment>(&res[0]);
    expect(fatal((idx != nullptr)));
    expect(eq(idx->key, "arguments"));
}};

UTest test_parse_number_only_keys{"key only have numbers", []() {
    std::string node = ".123.456";
    const auto parsed = query::parse(node);
    expect(fatal(parsed.has_value()));
    const query::types::Query &res = parsed.value();
    for (auto [i, seg] : std::views::enumerate(res)) {
        const auto *idx = std::get_if<query::types::KeySegment>(&seg);
        switch (i) {
        case 0:
            expect(eq(idx->key, "123"));
            break;
        case 1:
            expect(eq(idx->key, "456"));
            break;
        }
    }
}};

UTest test_parse_number_and_letters_mixed_keys{
  "can parse keys mixed with numbers and letters", []() {
    const std::string node = ".1a.2b.3c";
    const auto parsed = query::parse(node);
    expect(fatal(parsed.has_value()));
    const auto &res = parsed.value();

    for (const auto [i, seg] : std::views::enumerate(res)) {
        const auto *idx = std::get_if<query::types::KeySegment>(&seg);
        switch (i) {
        case 0:
            expect(eq(idx->key, "1a"));
            break;
        case 1:
            expect(eq(idx->key, "2b"));
            break;
        case 2:
            expect(eq(idx->key, "3c"));
            break;
        }
    }
}};

UTest test_combination{"keys and index combination: .first[1].third", []() {
    std::string node = ".first[1].third";
    auto parsed = query::parse(node);

    const query::types::Query &res = parsed.value();
    expect(res.size() == 3);
    const auto *first = std::get_if<query::types::KeySegment>(&res[0]);
    const auto *second = std::get_if<query::types::IndexSegment>(&res[1]);
    const auto *third = std::get_if<query::types::KeySegment>(&res[2]);
    expect(eq(first->key, "first"));
    expect(eq(second->index, 1));
    expect(eq(third->key, "third"));
}};
