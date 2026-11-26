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
    std::size_t max_preview_keys = 5;
};

namespace {

void append_indent(std::string &out, std::size_t depth, std::size_t width) {
    out.append(depth * width, ' ');
}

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

    out += std::format("Array [{} items] [\n", node.size());
    for (std::size_t i = 0; i < node.size(); ++i) {
        append_indent(out, current_depth + 1, opts.indent_width);
        out += std::format("[{}]: ", i);
        format_node(node[i], current_depth + 1, opts, out);
        out += '\n';
    }
    append_indent(out, current_depth, opts.indent_width);
    out += ']';
}

} // namespace

std::string format(const nlohmann::json &json, FormatOptions options = {}) {
    std::string out;
    format_node(json, 0, options, out);
    return out;
}

void print(const nlohmann::json &json, FormatOptions options = {}) {
    std::println("{}", format(json, options));
}

} // namespace jsonkit::inspect
