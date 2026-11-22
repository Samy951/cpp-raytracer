# 4. Short commands with a Makefile

## Context

The CMake commands to configure, build, run and test are long and hard to remember, and we type them all day. We want short commands, like `npm run build` or `npm run start` in a JavaScript project.

We considered:

- **CMake presets alone**, with a workflow preset. Fewer commands, but they are still long: `cmake --workflow --preset unix-debug`.
- **Shell scripts**, such as `build.sh` and `test.sh`. Short to type, but one file per command, and they don't run on Windows either.
- **A task runner** such as `just`. Clear syntax, but one more tool to install in the dev container and on every machine.
- **A Makefile.** `make` is already in the dev container, and one file holds every command.

## Decision

We will add a `Makefile` at the root of the repository, with four commands that call the CMake presets:

- `make build`: configure and compile.
- `make run`: build, then run the program.
- `make test`: build, then run the tests with CTest.
- `make clean`: delete the build folder.

The preset defaults to `unix-debug`, and can be changed with `make test PRESET=...`. On Windows without the container, the presets give the same commands: `cmake --workflow --preset windows-debug`, and the `windows-debug-run` and `windows-debug-clean` build presets.

## Status

Accepted

## Consequences

- Four short commands to remember, the same in the dev container, on macOS, on Linux and in CI.
- `make run` and `make test` always build first, so nobody runs stale code.
- `make` is not available on Windows by default: Windows users without the container use the longer preset commands.
- A Makefile needs tabs, not spaces, and Windows line endings break it.
- `make clean` deletes the downloaded dependencies too, so the next build needs internet access again.
- The Makefile and the presets must be kept in sync.
