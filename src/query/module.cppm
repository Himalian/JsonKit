module;

export module jsonkit:query;
import std;
import jsonkit;

namespace jsonkit::query::tokens {}
namespace jsonkit::query::types {
struct IndexSegment {
    std::size_t index;
};
struct KeySegment {
    std::string_view key;
};
using PathSegment = std::variant<IndexSegment, KeySegment>;

struct Query {
    std::vector<PathSegment> segments;
    auto begin() const { return segments.begin(); }
    auto end() const { return segments.end(); }
    auto empty() const { return segments.empty(); }
    auto is_empty() const { return segments.empty(); }
};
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
