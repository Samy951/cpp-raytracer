#pragma once

#include <string>

#include "image/image.h"
#include "io/image_saver.h"

// Saves an image as a JPEG file, with stb_image_write: see ADR 12.
class JpegSaver : public ImageSaver {
  public:
    void save(const Image& image, const std::string& path) const override;
};
