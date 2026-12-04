module;

export module jsonkit:cli;

import mcpplibs.cmdline;

export namespace jsonkit::cli {
int run(int argc, char *argv[]);
}

namespace jsonkit::cli {
using namespace mcpplibs::cmdline;
App inspect_subcommand();
App get_cmd();
App compress_subcommand();
} // namespace jsonkit::cli
