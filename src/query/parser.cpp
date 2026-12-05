module;
#include <lexy/action/parse.hpp>
#include <lexy/callback.hpp>
#include <lexy/dsl.hpp>
#include <lexy/input/string_input.hpp>

module jsonkit;
import std;
import :query;

namespace jsonkit::query::rules {
namespace dsl = lexy::dsl;
using namespace jsonkit::query::types;
// e.g. [3]
struct index_rule {
    static constexpr auto rule =
      dsl::square_bracketed(dsl::integer<std::size_t>);
    static constexpr auto value = lexy::construct<IndexSegment>;
};

// e.g. arguments
struct ident_rule {
    static constexpr auto rule = dsl::identifier(
      dsl::ascii::alpha_underscore, dsl::ascii::alpha_digit_underscore);
    static constexpr auto value =
      lexy::as_string<std::string, lexy::utf8_char_encoding>
      | lexy::construct<KeySegment>;
};

// e.g. <node>.arguments
struct key_rule {
    static constexpr auto rule = dsl::period >> dsl::p<ident_rule>;
    static constexpr auto value = lexy::forward<KeySegment>;
};

using jsonkit::query::types::PathSegment;

struct tail_rule {
    static constexpr auto rule =
      dsl::list(dsl::p<key_rule> | dsl::p<index_rule>);
    static constexpr auto value = lexy::as_list<Query>;
};

struct node_rule {
    static constexpr auto rule =
      dsl::period >> ((dsl::peek(dsl::lit_c<'['>) >> dsl::p<tail_rule>)
                      | (dsl::peek(dsl::ascii::alpha_underscore)
                         >> (dsl::p<ident_rule> + dsl::opt(dsl::p<tail_rule>)))
                      | dsl::eof)
        + dsl::eof;
    static constexpr auto value = lexy::callback<Query>([]() {
        return Query{};
    }, [](Query segs) { return segs; }, [](KeySegment first, lexy::nullopt) {
        Query segs;
        segs.emplace_back(std::move(first));
        return segs;
    }, [](KeySegment first, Query rest) {
        Query segs;
        segs.reserve(rest.size() + 1);
        segs.emplace_back(std::move(first));
        for (auto &seg : rest) {
            segs.emplace_back(std::move(seg));
        }
        return segs;
    });
};
} // namespace jsonkit::query::rules
namespace jsonkit::query::parser {
using namespace jsonkit::query::types;
using namespace jsonkit::query::rules;
std::expected<types::Query, types::ParseError>
parse(std::string_view node_expr) {
    auto input = lexy::string_input<lexy::utf8_char_encoding>(node_expr);
    auto result = lexy::parse<rules::node_rule>(input, lexy::noop);
    if (!result.is_success() || !result.has_value()) {
        return std::unexpected(types::ParseError{
          .message = "invalid query expression", .offset = 0});
    }
    return std::move(result).value();
}
} // namespace jsonkit::query::parser
