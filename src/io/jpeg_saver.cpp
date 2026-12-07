#include "io/jpeg_saver.h"

#include <cmath>
#include <stdexcept>
#include <vector>

#include "stb_image_write.h"

// Out of 100: high enough that a flat colour comes back almost unchanged (ADR 12).
static const int jpegQuality = 90;

// 0..1 to 0..255, rounded to the nearest.
static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255));
}

void JpegSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (unsigned int y = 0; y < image.height(); y++) {
        for (unsigned int x = 0; x < image.width(); x++) {
            Colour colour = image.pixel(x, y);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }
    const int channels = 3;
    int written = stbi_write_jpg(path.c_str(), static_cast<int>(image.width()), static_cast<int>(image.height()),
                                 channels, bytes.data(), jpegQuality);
    if (written == 0) {
        throw std::runtime_error("could not write the JPEG file " + path);
    }
}
