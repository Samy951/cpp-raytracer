# 8. Save images as PNG files, with LodePNG

## Context

The client opens our images in ordinary image viewers, so we save them as PNG. A PNG file is compressed and has checksums, so we use a library rather than write the format ourselves.

We compared four options:

- **libpng.** The reference library. Its API is in C and takes many calls to save one image, and it is not in our dev container.
- **stb_image_write.** A single header, in the public domain. Its API is in C, with raw pointers, and its PNG files are larger.
- **LodePNG.** One `.cpp` and one `.h`, under the zlib licence, with no dependencies. Its API is in C++ and uses `std::vector`. It is slower than the others at saving.
- **Writing PPM files ourselves.** No library at all, but most viewers can't open PPM, and the files are far bigger.

## Decision

We will save images with LodePNG. CMake downloads it with `FetchContent`, as for Catch2, pinned to commit `7b2893e35891c0c85bee5595caafaf3c2044b409`, because LodePNG has no releases. It has no CMake project of its own, so our `CMakeLists.txt` builds it as a static library.

Only `src/io/` uses LodePNG, behind our own interface, `ImageSaver`, implemented by `PngSaver`. `raytracer_core` links LodePNG as `PRIVATE`, so the rest of the code can't include it.

## Status

Accepted

## Consequences

- The client can open our images in any viewer. Our 400 × 300 picture takes about 11 KB, where a text PPM of the same size takes hundreds of kilobytes.
- LodePNG is two files with no dependencies, and it is not added to the dev container: CMake downloads it.
- The first configure needs internet access to download it, in the dev container and in CI.
- LodePNG has no releases, so we pin a commit, and upgrading it is a manual change.
- LodePNG is slower than the other libraries at saving. We accept this for its simple C++ API.
- Changing library or format means a new class behind `ImageSaver`, and no change to the code that calls it.
- `ImageSaver` is one more layer, with a single implementation for now.
