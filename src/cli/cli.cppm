module;

export module jsonkit:cli;

import std;
import mcpplibs.cmdline;
import nlohmann.json;

export namespace jsonkit::cli {
int run(int argc, char *argv[]);
}

namespace jsonkit::cli {
using namespace mcpplibs::cmdline;

struct InputTarget {
    std::string file_path; // "-" means stdin
    std::string query_expr;
};

bool looks_like_query(std::string_view arg);
InputTarget resolve_target(const ParsedArgs &p);
std::expected<nlohmann::json, std::string>
load_json_input(std::string_view file_path);

App inspect_subcommand();
App get_cmd();
App compress_subcommand();
} // namespace jsonkit::cli
