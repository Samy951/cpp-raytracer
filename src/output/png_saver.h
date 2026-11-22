#pragma once

#include <string>

#include "image/image.h"
#include "output/image_saver.h"

// Saves an image as a PNG file, with LodePNG.
class PngSaver : public ImageSaver {
  public:
    void save(const Image& image, const std::string& path) const override;
};
