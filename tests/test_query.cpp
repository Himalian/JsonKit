import std;

import jsonkit;

import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace jsonkit;

UTest test_parse_index{"Index expression", []() {
    std::string node = ".[2]";
    auto parsed = query::parse(node);
    expect(parsed.has_value());
    if (!parsed.has_value()) {
        return;
    }

    const query::types::Query &res = parsed.value();
    expect(eq(res.size(), std::size_t{1}));
    if (res.size() != 1) {
        return;
    }

    const auto *idx = std::get_if<query::types::IndexSegment>(&res[0]);
    expect(idx != nullptr);
    if (idx != nullptr) {
        expect(eq(idx->index, std::size_t{2}));
    }
}};

UTest test_parse_key{"Key expression", []() {
    std::string node = ".arguments";
    auto parsed = query::parse(node);

    const query::types::Query &res = parsed.value();

    const auto *idx = std::get_if<query::types::KeySegment>(&res[0]);
    expect(idx != nullptr);
    expect(eq(idx->key, "arguments"));
}};
