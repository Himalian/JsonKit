// Example output (default max_depth = 1):
//   Object (6 properties) {
//     version: String ("1.2.0")
//     debug: Bool (true)
//     servers: Array [3 items]
//     paths: Object { root, cache, logs }
//     timeout: Number (3000)
//     tags: Array [0 items]
//   }
// Root node as primitive:
//   String ("Hello")
module;

module jsonkit:inspect;

import nlohmann.json;
import std;

namespace jsonkit::inspect {

struct FormatOptions {
    std::size_t max_depth = 1;
    std::size_t indent_width = 2;
    std::size_t max_preview_keys = 4;
};

namespace {

void append_indent(std::string &out, std::size_t depth, std::size_t width) {
    out.append(depth * width, ' ');
}

/// Formats a scalar (non-container) JSON value with its type label.
///
/// Produces representations such as `String ("...")`, `Bool (true)`,
/// `Number (42)`, or `Null`. Falls back to `<type_name> (<dump>)` for any
/// other JSON value type.
///
/// @param val The primitive JSON value to format.
/// @return A single-line type-annotated representation of `val`.
///
/// @examples
/// - `"Hello"` -> `String ("Hello")`
/// - `true` -> `Bool (true)`
/// - `42` -> `Number (42)`
/// - `null` -> `Null`
std::string format_primitive(const nlohmann::json &val) {
    if (val.is_string()) {
        return std::format("String ({})", val.dump());
    }
    if (val.is_boolean()) {
        return std::format("Bool ({})", val.get<bool>() ? "true" : "false");
    }
    if (val.is_number()) {
        return std::format("Number ({})", val.dump());
    }
    if (val.is_null()) {
        return "Null";
    }
    return std::format("{} ({})", val.type_name(), val.dump());
}

/// Formats a JSON value as a collapsed single-line summary.
///
/// Used when a container is empty or has reached `opts.max_depth`:
/// - Empty objects render as `Object {}`; non-empty objects preview up to
///   `opts.max_preview_keys` keys (`Object { k1, k2, ... (+N more) }`).
/// - Arrays render as `Array [N items]`.
/// - Primitives delegate to `format_primitive`.
///
/// @param val The JSON value to summarize.
/// @param opts Formatting options controlling the maximum previewed keys.
/// @return A single-line summary string for `val`.
///
/// @examples
/// - `{}` -> `Object {}`
/// - `{"a": 1, "b": 2}` -> `Object { a, b }`
/// - `{"k1": 1, "k2": 2, "k3": 3, "k4": 4, "k5": 5}` (max_preview_keys = 4)
///   -> `Object { k1, k2, k3, k4, ... (+1 more) }`
/// - `[1, 2, 3]` -> `Array [3 items]`
/// - `[]` -> `Array [0 items]`
std::string format_summary(const nlohmann::json &val,
                           const FormatOptions &opts) {
    if (val.is_object()) {
        if (val.empty()) {
            return "Object {}";
        }

        std::string keys;
        std::size_t count = 0;
        for (const auto &item : val.items()) {
            if (count >= opts.max_preview_keys) {
                break;
            }
            if (count > 0) {
                keys += ", ";
            }
            keys += item.key();
            ++count;
        }

        if (val.size() > opts.max_preview_keys) {
            keys += std::format(", ... (+{} more)",
                                val.size() - opts.max_preview_keys);
        }
        return std::format("Object {{ {} }}", keys);
    }

    if (val.is_array()) {
        return std::format("Array [{} items]", val.size());
    }

    return format_primitive(val);
}

/// Recursively formats a JSON node and appends the result to `out`.
///
/// Primitives are formatted via `format_primitive`. Empty containers and
/// containers at `current_depth >= opts.max_depth` are collapsed via
/// `format_summary`. Otherwise, objects and arrays are expanded across
/// multiple lines with child entries indented at `current_depth + 1`.
///
/// @param node The current JSON node to format.
/// @param current_depth Current nesting depth (0 for the root node).
/// @param opts Formatting options controlling depth limit and indentation.
/// @param out Output buffer to append the formatted text into.
///
/// @examples
/// - `[1, 2]` (current_depth = 0, max_depth = 0) -> `Array [2 items]`
/// - `[1, 2]` (current_depth = 0, max_depth = 1) ->
///   ```
///   Array [2 items] [
///     [0]: Number (1)
///     [1]: Number (2)
///   ]
///   ```
/// - `{"a": {"x": 1}}` (current_depth = 0, max_depth = 1) ->
///   ```
///   Object (1 properties) {
///     a: Object { x }
///   }
///   ```
void format_node(const nlohmann::json &node, std::size_t current_depth,
                 const FormatOptions &opts, std::string &out) {
    if (!node.is_object() && !node.is_array()) {
        out += format_primitive(node);
        return;
    }

    if (current_depth >= opts.max_depth || node.empty()) {
        out += format_summary(node, opts);
        return;
    }

    if (node.is_object()) {
        out += std::format("Object ({} properties) {{\n", node.size());
        for (const auto &item : node.items()) {
            append_indent(out, current_depth + 1, opts.indent_width);
            out += item.key();
            out += ": ";
            format_node(item.value(), current_depth + 1, opts, out);
            out += '\n';
        }
        append_indent(out, current_depth, opts.indent_width);
        out += '}';
        return;
    }

    // format arrays
    out += std::format("Array [{} items] [\n", node.size());
    const std::size_t limit = std::min(node.size(), opts.max_preview_keys);
    for (std::size_t i = 0; i < limit; ++i) {
        append_indent(out, current_depth + 1, opts.indent_width);
        out += std::format("[{}]: ", i);
        format_node(node[i], current_depth + 1, opts, out);
        out += '\n';
    }
    if (node.size() > limit) {

        append_indent(out, current_depth + 1, opts.indent_width);
        out += std::format("... (+{} more)\n", node.size() - limit);
    }
    append_indent(out, current_depth, opts.indent_width);
    out += ']';
}

} // namespace

/// Formats a JSON value into a human-readable structural preview.
///
/// Recursively expands objects and arrays up to `options.max_depth` levels,
/// indenting each level by `options.indent_width` spaces. Containers at or
/// beyond `options.max_depth` (as well as empty containers) are collapsed into
/// a single-line summary, showing up to `options.max_preview_keys` keys for
/// objects.
///
/// @param json The root JSON value to format.
/// @param options Formatting controls (depth limit, indentation, key preview
/// limit).
/// @return The formatted preview string without a trailing newline.
///
/// @examples
/// - `"Hello"` -> `String ("Hello")`
/// - `[1, 2, 3]` (max_depth = 0) -> `Array [3 items]`
/// - `{"a": "x", "b": {"c": 1}}` (max_depth = 1) ->
///   ```
///   Object (2 properties) {
///     a: String ("x")
///     b: Object { c }
///   }
///   ```
std::string format(const nlohmann::json &json, FormatOptions options = {}) {
    std::string out;
    format_node(json, 0, options, out);
    return out;
}

void print(const nlohmann::json &json, FormatOptions options = {}) {
    std::println("{}", format(json, options));
}

} // namespace jsonkit::inspect
