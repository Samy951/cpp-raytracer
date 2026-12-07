# cpp-raytracer

A ray tracer written in C++, as a student project. `make run` renders a red ball and a blue triangle on a grey floor, lit by a far-away light that plays the sun, to `image.jpg`.

## Documents

- [Discovery report](docs/discovery/discovery-report.md): the client's problem, the interview and the state of the art.
- [Domain model](docs/domain/domain-model.md): the concepts of the domain and how they relate.
- [Architecture decisions](docs/adr/): every decision we made, and why.

## Code layout

One folder per concept ([ADR 6](docs/adr/0006-folder-per-concept.md)), with its tests in the matching folder under `tests/`:

- `src/math/`: `Vector`.
- `src/colour/`: `Colour`.
- `src/geometry/`: `Ray`, `HitInfo`, the `Shape` interface, `Sphere`, `Plane` and `Triangle`.
- `src/material/`: the `Material` interface, `FlatShader` and `LambertShader`.
- `src/light/`: `Light`, a point light.
- `src/scene/`: `Scene`, the shapes and the light.
- `src/render/`: `Camera` and `trace`.
- `src/image/`: `Image`.
- `src/io/`: `ImageSaver`, `PngSaver` and `JpegSaver`.

## Requirements

- Docker Desktop (or Docker Engine on Linux), running.
- VS Code with the Dev Containers extension, or Zed.

The compiler, CMake, `make` and the debugger are inside the dev container, so every machine builds with the same tools.

## Open the project in its dev container

- VS Code: run **Dev Containers: Reopen in Container** from the command palette.
- Zed: accept the **Open in Dev Container** prompt, or run `projects: open dev container`.

The first start takes a few minutes: Docker builds the image, and CMake downloads its dependencies, which needs internet access.

Run every command below in the editor's terminal, inside the container.

## Commands

```sh
make build   # configure and compile
make run     # build, then run
make test    # build, then run the tests
make clean   # delete the build folder
```

`make test` ends with `100% tests passed`.

## Test-driven development

The tests use [Catch2](https://github.com/catchorg/Catch2) v3, and CTest runs them. Every change follows the same cycle:

1. **Red:** write a test in `tests/` for the behaviour you want. Run `make test`: the new test fails, or does not compile yet.
2. **Green:** write the smallest code in `src/` that makes it pass.
3. **Refactor:** clean up the code, then run `make test` again. It must stay green.

A test looks like this:

```cpp
#include <catch2/catch_test_macros.hpp>

#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("a + b adds each component", "[vector]") {
    requireVectorsEqual(Vector(3, 4, 0) + Vector(4, -3, 0), Vector(7, 1, 0));
}
```

Expected values come from the maths, worked out by hand. Doubles are compared with a tolerance, using the helpers in [tests/test_helpers.h](tests/test_helpers.h).

To add a test file, create it in the folder under `tests/` that matches the code's folder under `src/`, and add it to the `add_executable` list in [tests/CMakeLists.txt](tests/CMakeLists.txt).

## Without the dev container

On Windows, with Visual Studio 2022 ("Desktop development with C++") and CMake 3.25 or newer, `make` is not available, so use the presets:

```powershell
cmake --workflow --preset windows-debug      # configure, build and test
cmake --build --preset windows-debug-run     # build, then run
cmake --build --preset windows-debug-clean   # clean
```

On macOS or Linux, install a C++20 compiler, CMake 3.25 or newer and `make`, then use the same commands as in the container.

## Contributing

- [CONTRIBUTING.md](CONTRIBUTING.md): set up the dev container, the commands, how we work with TDD, how we use ADRs, and how to submit a change.
- [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md): how we treat each other.
- Pull requests and issues come with templates, in [.github/](.github/).
- Every pull request is built and tested in the dev container by the [CI](.github/workflows/ci.yml).

## Licence

[MIT](LICENSE).
