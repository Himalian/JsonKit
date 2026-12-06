export module jsonkit:query;
import std;
import nlohmann.json;
export import :query.types;

namespace jsonkit::query::rules {}
namespace jsonkit::query::parser {
export std::expected<types::Query, types::ParseError>
parse(std::string_view node_expr);
} // namespace jsonkit::query::parser

export namespace jsonkit::query {
using parser::parse;
using types::EvalError;
std::expected<const nlohmann::json *, types::EvalError>
eval(const nlohmann::json &root, const types::Query &query);
} // namespace jsonkit::query
