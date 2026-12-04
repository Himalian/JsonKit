module;

module jsonkit;

import :cli;
import mcpplibs.cmdline;
import std;

namespace jsonkit::cli {
using namespace mcpplibs::cmdline;
App compress_subcommand() {
    auto app = App("compress");
    return app;
}
} // namespace jsonkit::cli
