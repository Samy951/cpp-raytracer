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
