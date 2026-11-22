#pragma once

#include <string>

#include "image/image.h"

// Saves an image to a file. Each file format is one implementation: see ADR 8.
class ImageSaver {
  public:
    virtual ~ImageSaver() = default;
    // Every saver writes the whole image to path, or throws a std::runtime_error.
    virtual void save(const Image& image, const std::string& path) const = 0;
};
