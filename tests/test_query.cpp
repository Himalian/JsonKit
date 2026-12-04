import std;

import jsonkit;

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_parse{"123", []() { std::string node = ".[2].arguments[4]"; }};
