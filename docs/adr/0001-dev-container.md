# 1. Develop in a dev container

## Context

Everyone in the class has a different laptop: macOS, Windows and Linux, on ARM or x86-64 processors. The client's partner studios will contribute too, on machines we don't know. We want the same tools on every laptop and for every contributor, so that the code compiles and the tests behave the same way for everyone.

We considered:

- **Installing the tools on each machine.** Every contributor installs their own compiler and CMake, in their own versions. Builds and test results then depend on who runs them.
- **A virtual machine.** The same tools for everyone, but heavier to share and slower to start, and not built into our editors.
- **A dev container.** A Docker image described in the repository, which VS Code and Zed open directly.

## Decision

We will develop inside a dev container, described in `.devcontainer/`. Its image starts from `mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04` and adds `cmake`, `clang`, `clangd`, `clang-format`, `gdb` and `git`. Contributors open the project with VS Code (Dev Containers extension) or Zed, and run every build, run and test command in the container.

## Status

Proposed

## Consequences

- Everyone builds with the same Linux, compiler and CMake, whatever their laptop.
- A new contributor only needs Docker and an editor to start.
- Everyone needs Docker installed and running.
- The first start is slow: Docker builds the image.
- The container runs Linux, so working in it does not test a native macOS or Windows build. The processor stays the contributor's own: ARM on a recent Mac, x86-64 on most PCs.
