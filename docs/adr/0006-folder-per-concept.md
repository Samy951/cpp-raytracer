# 6. One folder per concept

## Context

Until now, all the code sat in one flat `src/` folder, and all the tests in one flat `tests/` folder. That works for one or two classes, but a ray tracer grows many: vectors, rays, shapes, colours, materials, a camera, images. In one folder they would be hard to tell apart, and it would not be clear which test file goes with which class.

We want to find a class, and its tests, from its concept, and we want to decide it now, while there is only one class to place.

We considered:

- **Keeping one flat folder.** Nothing to decide, but it doesn't scale.
- **One folder per kind of file**, such as `headers/` and `sources/`. It groups files by what they are, not by what they mean, so one concept is spread over two places.
- **One folder per concept.** Each folder groups the header, the source and the tests of one idea of the domain.

## Decision

Each concept gets its own folder under `src/`, holding its headers and sources. For example, `Vector` lives in `src/math/vector.h` and `src/math/vector.cpp`.

The tests mirror this layout: the tests of `src/math/vector.cpp` live in `tests/math/test_vector.cpp`.

Includes always start from `src/`, for example `#include "math/vector.h"`.

## Status

Accepted

## Consequences

- A class, and its tests, are found from the folder of their concept.
- An include line shows where a header comes from.
- Moving a file means changing the CMake lists, the includes that name it, and the matching test.
- Someone has to decide which concept a new class belongs to, and a folder with one file can look like too much at first.
- Nothing stops one folder from using another's internals, and nothing yet stops two folders from depending on each other.

## Left out for now

- **Namespaces**, such as `raytracer::Vector`: worth it when two classes want the same name, or when other studios use our code inside theirs.
- **One library per folder**: worth it when we want the build to enforce which folder may depend on which.
- **A separate `include/` folder** for public headers: worth it when we ship the ray tracer as a library.
