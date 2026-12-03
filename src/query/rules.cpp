module;
#include <lexy/dsl.hpp>
module jsonkit;
import std;
import :query;

namespace jsonkit::query::rules {
namespace dsl = lexy::dsl;
using namespace jsonkit::query::types;
// e.g. [3]
struct index_rule {
    static constexpr auto rule =
      dsl::square_bracketed(dsl::digits<dsl::decimal>);
    static constexpr auto value = lexy::construct<IndexSegment>;
};

// e.g. <node>.arguments
struct key_rule {
    static constexpr auto rule = dsl::period
      >> dsl::identifier(dsl::ascii::alpha, dsl::ascii::alpha_digit_underscore);
    static constexpr auto value = lexy::construct<KeySegment>;
};

using jsonkit::query::types::PathSegment;

struct node_rule {
    static constexpr auto rule = dsl::period
      >> dsl::list(dsl::p<key_rule> | dsl::p<index_rule>);
    static constexpr auto value = lexy::construct<std::vector<PathSegment>>;
};
} // namespace jsonkit::query::rules
