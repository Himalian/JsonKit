module;

export module jsonkit:cli;

import mcpplibs.cmdline;

export namespace jsonkit::cli {
int run(int argc, char *argv[]);
}

namespace jsonkit::cli {
mcpplibs::cmdline::App inspect_subcommand();
mcpplibs::cmdline::App get_cmd();
} // namespace jsonkit::cli
