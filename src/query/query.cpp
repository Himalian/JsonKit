module;

module jsonkit;
import std;
import nlohmann.json;

using namespace jsonkit::query::types;

namespace jsonkit::query {
std::expected<const nlohmann::json, types::EvalError>
eval(const nlohmann::json &root, const types::Query &query) {
    const auto *cur = &root;

    for (std::size_t step = 0; step < query.size(); step++) {
        const auto &seg = query[step];
        if (const auto *key = std::get_if<KeySegment>(&seg)) {
            if (!cur->is_object()) {
                return std::unexpected(EvalError{
                  .message = std::format("cannot access key '{}' on {}",
                                         key->key, cur->type_name()),
                  .segment_index = step});
            }
            const nlohmann::json::const_iterator it = cur->find(key->key);
            if (it == cur->end()) {
                return std::unexpected(EvalError{
                  .message = std::format("key '{}' not found", key->key),
                  .segment_index = step});
            }
            cur = &(*it);
        } else if (const auto *index = std::get_if<IndexSegment>(&seg)) {
            if (!cur->is_array()) {
                return std::unexpected(EvalError{
                  .message = std::format("cannot access index [{}] on {}",
                                         index->index, cur->type_name()),
                  .segment_index = step});
            }
            if (index->index >= cur->size()) {
                return std::unexpected(EvalError{
                  .message = std::format("index [{}] out of bounds (size {})",
                                         index->index, cur->size()),
                  .segment_index = step});
            }
            cur = &(*cur)[index->index];
        }
    }

    return *cur;
}
} // namespace jsonkit::query
