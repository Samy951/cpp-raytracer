# Contributing

Thank you for helping. This guide explains how to set up the project, how we work, and how to submit a change. By contributing, you agree that your work is released under the project's [MIT licence](LICENSE), and that you follow our [code of conduct](CODE_OF_CONDUCT.md).

## Set up the dev container

Everyone works in the same dev container, so that the code builds and the tests run the same way on every machine ([ADR 1](docs/adr/0001-dev-container.md)).

1. Install Docker Desktop (or Docker Engine on Linux), and start it.
2. Install VS Code with the Dev Containers extension, or Zed.
3. Clone the repository. On Windows, clone it inside WSL, so that Git keeps the Linux line endings that the `Makefile` needs.
4. Open the folder, then:
   - VS Code: run **Dev Containers: Reopen in Container** from the command palette.
   - Zed: accept the **Open in Dev Container** prompt, or run `projects: open dev container`.

The first start takes a few minutes, and needs internet access to download the dependencies. Run every command below in the editor's terminal, inside the container.

## Commands

```sh
make build   # configure and compile
make run     # build, then run
make test    # build, then run the tests
make clean   # delete the build folder
```

See [ADR 4](docs/adr/0004-makefile.md) for why we use a Makefile, and the [README](README.md) for Windows without the container.

## How we work: test-driven development

Every change starts with a test ([ADR 3](docs/adr/0003-catch2.md)):

1. **Red:** write a test in `tests/`, in the folder that matches the code's folder under `src/`. Run `make test` and watch it fail.
2. **Green:** write the smallest code that makes it pass.
3. **Refactor:** clean up, and run `make test` again. It must stay green.

Expected values in tests come from the maths, not from running the code. A new test file must be added to the list in `tests/CMakeLists.txt`.

## Architecture decisions

Our decisions, and the reasons for them, are recorded as architecture decision records (ADRs) in [docs/adr/](docs/adr/). Read them before changing the build, the tools, the tests or the structure of the code.

- Don't go against an accepted ADR in a pull request.
- To change a decision, or to bring in a new tool, library or service, write a new ADR with the next free number and status **Proposed**, in the same format: Title, Context, Decision, Status, Consequences. Mention the options you didn't take, and the downsides of the one you chose.
- An ADR is never edited once it is accepted. A new ADR supersedes it, and the old one is marked as superseded.
- Only the maintainers set an ADR to **Accepted**.

## Submit a change

1. Create a branch for your change.
2. Make your change test first, and run `make test` in the dev container.
3. Open a pull request, and fill in its template.
4. The CI builds the project and runs the tests in the same dev container ([ADR 5](docs/adr/0005-ci.md)). It must pass before the pull request is merged.

To report a bug or ask for a feature, open an issue with one of the templates.
