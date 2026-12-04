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

// e.g. <node>.arguments
struct key_rule {
    static constexpr auto rule = dsl::period
      >> dsl::identifier(dsl::ascii::alpha, dsl::ascii::alpha_digit_underscore);
    static constexpr auto value =
      lexy::as_string<std::string, lexy::utf8_char_encoding>
      | lexy::construct<KeySegment>;
};

using jsonkit::query::types::PathSegment;

struct node_rule {
    static constexpr auto rule = dsl::period
      >> dsl::list(dsl::p<key_rule> | dsl::p<index_rule>);
    static constexpr auto value = lexy::as_list<std::vector<PathSegment>>;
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
        return std::unexpected(
          types::ParseError{.message = "invalid query expression", .offset = 0});
    }
    return std::move(result).value();
}
} // namespace jsonkit::query::parser
