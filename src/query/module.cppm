module;

export module jsonkit:query;
import std;
import jsonkit;

namespace jsonkit::query::rules {}
export namespace jsonkit::query::types {
struct IndexSegment {
    std::size_t index;
};
struct KeySegment {
    std::string key;
};
using PathSegment = std::variant<IndexSegment, KeySegment>;
using Query = std::vector<PathSegment>;

struct ParseError {
    std::string message;
    std::size_t offset;
};
} // namespace jsonkit::query::types
namespace jsonkit::query::parser {
export std::expected<types::Query, types::ParseError>
parse(std::string_view node_expr);

}
export namespace jsonkit::query {
using parser::parse;
} // namespace jsonkit::query
