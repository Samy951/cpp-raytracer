# 12. Save images as JPEG files, with stb_image_write

## Context

The client's screening room has a preview tool that only opens JPEG files, so `make run` must write a JPEG. JPEG compression is far more complex than PNG, so we use a library. We save files behind our own interface, `ImageSaver` ([ADR 8](0008-png-output.md)), so a new format should be one new class.

We compared three options:

- **libjpeg-turbo.** The reference library, fast and complete. Its API is in C and long to use: a compression structure, an error manager and several calls to save one image. It is not in our dev container, so the Dockerfile would have to change.
- **TooJpeg.** One small `.cpp` and one `.h` in C++, under the zlib licence. It only writes JPEG, so the tests would need another library to read the file back.
- **stb_image_write.** A single header, in the public domain or under the MIT licence, which writes JPEG with one call. We already looked at it for PNG. Its companion from the same project, `stb_image`, reads JPEG files, so the tests can read back what we write.

## Decision

We will save JPEG files with `stb_image_write`, in a new class `JpegSaver` that implements `ImageSaver`, at quality 90 out of 100. The tests read the file back with `stb_image`.

CMake downloads the stb project with `FetchContent`, as for Catch2 and LodePNG, pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`, because stb has no releases. The stb headers hold their own code: CMake writes one source file that compiles it once, into a small `stb` library. `raytracer_core` links it as `PRIVATE`, so only `src/io/` can include it. `main` writes `image.jpg` through a `JpegSaver`.

## Status

Proposed

## Consequences

- The preview tool can open our images.
- Adding JPEG is one new class and a build entry: `ImageSaver`, `PngSaver` and the render code don't change.
- One call saves a file. The API is in C, with a raw pointer to the bytes, but it stays inside `JpegSaver`.
- JPEG loses detail: the colours read back are close to the ones saved, not equal. The tests compare them with a tolerance.
- stb has no releases, so we pin a commit, and upgrading it is a manual change. The first configure needs internet access to download it, in the dev container and in CI.
- The project now has two image libraries, LodePNG for PNG and stb for JPEG. stb could write PNG too, but changing the PNG saver would mean changing code that works.
- `JpegSaver` turns colours into bytes the same way as `PngSaver`: a few lines that are written twice for now.
