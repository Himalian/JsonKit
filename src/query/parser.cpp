module;
#include <lexy/dsl.hpp>
module jsonkit;
import std;

namespace jsonkit::query::parser {
namespace dsl = lexy::dsl;
struct IndexSegment {
    std::size_t index;
};
// e.g. [3]
struct index_rule {
    static constexpr auto rule =
      dsl::square_bracketed(dsl::digits<dsl::decimal>);
    static constexpr auto value = lexy::construct<IndexSegment>;
};

struct KeySegment {
    std::string_view key;
};
// e.g. <node>.arguments
struct key_rule {
    static constexpr auto rule = dsl::period
      >> dsl::identifier(dsl::ascii::alpha, dsl::ascii::alpha_digit_underscore);
    static constexpr auto value = lexy::construct<KeySegment>;
};

using PathSegment = std::variant<KeySegment, IndexSegment>;

struct node_rule {
    static constexpr auto rule = dsl::period
      >> dsl::list(dsl::p<key_rule> | dsl::p<index_rule>);
    static constexpr auto value = lexy::construct<std::vector<PathSegment>>;
};
} // namespace jsonkit::query::parser
