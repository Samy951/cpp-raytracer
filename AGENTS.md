# AGENTS.md

## Commands

Run from the repository root, inside the dev container.

```sh
make build   # configure and compile
make run     # build, then run
make test    # build, then run the tests
make clean   # delete the build folder
```

On Windows without the container, use the presets: `cmake --workflow --preset windows-debug` (configure, build and test), `cmake --build --preset windows-debug-run` and `cmake --build --preset windows-debug-clean`.

## Architecture decisions

Our architecture decisions are in `docs/adr/`. Read them before changing the build, the tools or the test setup.

- Never go against an accepted ADR. To change a decision, write a new ADR with status Proposed and ask me.
- Never set an ADR to Accepted.

## How we work

- Test-driven development: write a failing test first, then only enough code to make it pass.
- Expected values in tests come from the maths, not from running the code. If a test fails, ask me before changing what it expects.
- One small step at a time. Do only what I ask for, nothing more.
- Keep the C++ simple. No advanced features unless I ask for them.
- Do not build or run anything on the host. The commands above run in the dev container.

## Source layout

New classes go in the folder of their concept, under `src/`, and their tests in the matching folder under `tests/` (ADR 6). Includes start from `src/`, for example `#include "math/vector.h"`.

## Code style

- Classes keep their data private, with full encapsulation.
- Private member variables start with `_`, for example `_x`.
- Accessors are named after what they return, without a `get` prefix: `x()`, not `getX()`.
- Each class has a header (`.h`) for its declaration and a separate source file (`.cpp`) for its code.

## Contributing

- How to contribute, for humans and AI alike: [CONTRIBUTING.md](CONTRIBUTING.md).
- Code of conduct: [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md). Licence: [MIT](LICENSE).
- Pull request and issue templates are in `.github/`. The CI in `.github/workflows/ci.yml` runs `make test` in the dev container on every pull request.
- Never publish anything, push, or change the repository's visibility without asking me.
