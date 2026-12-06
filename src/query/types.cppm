export module jsonkit:query.types;
import std;

export namespace jsonkit::query::types {
struct IndexSegment {
    std::size_t index;
    bool operator==(const IndexSegment &) const = default;
};

struct KeySegment {
    std::string key;
    bool operator==(const KeySegment &) const = default;
};

using PathSegment = std::variant<IndexSegment, KeySegment>;
using Query = std::vector<PathSegment>;

struct ParseError {
    std::string message;
    std::size_t offset;
};

struct EvalError {
    std::string message;
    std::size_t segment_index;
};
} // namespace jsonkit::query::types
