// A test of JsonKit: each object is a case `mcpp test` lists, selects and
// reports. More tests are more objects, or more files under tests/; a file
// defines no `main`.
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest smoke{"the project builds and its test runs",
            [] { expect(eq(1 + 1, 2)); }};
