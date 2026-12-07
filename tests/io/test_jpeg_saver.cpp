#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <vector>

#include "colour/colour.h"
#include "image/image.h"
#include "io/jpeg_saver.h"
#include "stb_image.h"

// JPEG loses a little detail, so a colour read back is close to the one saved, not equal.
// For one flat colour, each byte stays within a few steps of its value.
static const int jpegTolerance = 8;

TEST_CASE("a JPEG file can be read back, with the image's size and colours", "[jpeg]") {
    Image image(16, 8);
    for (unsigned int y = 0; y < 8; y++) {
        for (unsigned int x = 0; x < 16; x++) {
            image.setPixel(x, y, Colour(1, 0.5, 0));
        }
    }
    std::remove("test_jpeg_saver.jpg");
    JpegSaver saver;
    saver.save(image, "test_jpeg_saver.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load("test_jpeg_saver.jpg", &width, &height, &channels, 3);
    REQUIRE(data != nullptr);
    std::vector<int> bytes(data, data + width * height * 3);
    stbi_image_free(data);

    REQUIRE(width == 16);
    REQUIRE(height == 8);
    // Orange (1, 0.5, 0) is 255, 128, 0 in bytes: 0.5 * 255 = 127.5, rounded to 128.
    for (std::size_t i = 0; i < bytes.size(); i += 3) {
        REQUIRE(std::abs(bytes[i] - 255) <= jpegTolerance);
        REQUIRE(std::abs(bytes[i + 1] - 128) <= jpegTolerance);
        REQUIRE(std::abs(bytes[i + 2] - 0) <= jpegTolerance);
    }
}

TEST_CASE("saving a JPEG in a folder that doesn't exist throws", "[jpeg]") {
    JpegSaver saver;
    REQUIRE_THROWS_AS(saver.save(Image(2, 2), "no/such/folder/image.jpg"), std::runtime_error);
}
