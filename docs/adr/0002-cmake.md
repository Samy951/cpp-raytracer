# 2. Build with CMake, and run the tests with CTest

## Context

We need one description of how to build the project, which works on every platform: in the dev container, and natively on macOS, Linux and Windows. We also need one command that runs all the tests and says whether they pass. CMake is common in C++ projects and works across platforms.

We considered:

- **A hand-written Makefile.** Simple, but it only works where `make` exists, and not with Visual Studio on Windows.
- **Meson or Bazel.** Both work across platforms, but they are less common in C++ projects, so fewer contributors know them.
- **Project files for each IDE**, such as Visual Studio solutions and Xcode projects. One per platform, to keep in sync by hand.

## Decision

We will describe the build with CMake, version 3.25 or newer, in `CMakeLists.txt`. `CMakePresets.json` names the configurations, so that everyone uses the same commands: `unix-debug` in the dev container, on macOS and on Linux, and `windows` with Visual Studio.

The code lives in a library, `raytracer_core`, which the program and the tests share. Our own targets compile with warnings on (`-Wall -Wextra -Wpedantic`, or `/W4` with Visual Studio).

The tests run with CTest, which comes with CMake: `ctest --preset unix-debug`.

## Status

Proposed

## Consequences

- One build description serves every platform, and the presets give everyone the same commands.
- CTest needs no extra install: it comes with CMake.
- CMake is one more language to learn, and its syntax is verbose.
- CTest runs the tests but does not compile them: the project must be built first.
- A new source or test file must be added to the lists in `CMakeLists.txt` or `tests/CMakeLists.txt`.
