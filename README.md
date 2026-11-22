# cpp-raytracer

A ray tracer written in C++, as a student project. For now it is only the project's skeleton: a program that prints a greeting, and its tests.

The discovery report is in [docs/discovery/discovery-report.md](docs/discovery/discovery-report.md).

## Requirements

- Docker Desktop (or Docker Engine on Linux), running.
- VS Code with the Dev Containers extension, or Zed.

The compiler, CMake and the debugger are inside the dev container, so every machine builds with the same tools.

## Open the project in its dev container

- VS Code: run **Dev Containers: Reopen in Container** from the command palette.
- Zed: accept the **Open in Dev Container** prompt, or run `projects: open dev container`.

The first start takes a few minutes: Docker builds the image, and CMake downloads Catch2, which needs internet access.

Run every command below in the editor's terminal, inside the container.

## Build and run

```sh
cmake --preset unix-debug            # configure (first time only)
cmake --build --preset unix-debug    # compile
./build/unix-debug/raytracer         # run
```

The program prints `Hello, World!`.

## Test

The tests use [Catch2](https://github.com/catchorg/Catch2) v3, and CTest runs them. CTest does not compile, so build first:

```sh
cmake --build --preset unix-debug
ctest --preset unix-debug
```

Expected result: `100% tests passed, 0 tests failed out of 2`.

## Test-driven development

Every change follows the same cycle:

1. **Red:** write a test in `tests/` for the behaviour you want. Build and run the tests: the new test fails, or does not compile yet.
2. **Green:** write the smallest code in `src/` that makes it pass.
3. **Refactor:** clean up the code, then run the tests again. They must stay green.

A test looks like this:

```cpp
#include <catch2/catch_test_macros.hpp>

#include "greeting.h"

TEST_CASE("greeting uses the given name", "[greeting]") {
    REQUIRE(greeting("Ray") == "Hello, Ray!");
}
```

To add a test file, create `tests/test_<topic>.cpp` and add it to the `add_executable` list in [tests/CMakeLists.txt](tests/CMakeLists.txt). To run only some tests, filter by name: `ctest --preset unix-debug -R greeting`.

## Without the dev container

On Windows, with Visual Studio 2022 ("Desktop development with C++") and CMake 3.25 or newer:

```powershell
cmake --preset windows
cmake --build --preset windows-debug
.\build\windows\Debug\raytracer.exe
ctest --preset windows-debug
```

On macOS or Linux, install a C++20 compiler and CMake 3.25 or newer, then use the same commands as in the container.

## Layout

- `src/`: the code. Everything except `main.cpp` goes into the `raytracer_core` library, which the program and the tests share.
- `tests/`: the unit tests.
- `.devcontainer/`: the dev container's image and settings.
- `docs/`: project documents.
