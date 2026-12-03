module;
#include <lexy/dsl.hpp>

module jsonkit;
import std;
import :query;

namespace jsonkit::query::parser {
using namespace jsonkit::query::types;
std::expected<types::Query, types::ParseError>
parse(std::string_view node_expr) {}
} // namespace jsonkit::query::parser
