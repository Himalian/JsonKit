module jsonkit;
import std;
import nlohmann.json;

namespace jsonkit::query {
std::expected<const nlohmann::json *, types::EvalError>
eval(const nlohmann::json &root, const types::Query &query) {
    (void)root;
    (void)query;
    return std::unexpected(types::EvalError{
      .message = "not implemented",
      .segment_index = 0,
    });
}
} // namespace jsonkit::query
