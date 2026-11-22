#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "image/image.h"
#include "test_helpers.h"

TEST_CASE("an image has the width and height it was made with", "[image]") {
    Image image(5, 3);
    REQUIRE(image.width() == 5u);
    REQUIRE(image.height() == 3u);
}

TEST_CASE("a new image is black everywhere", "[image]") {
    Image image(5, 3);
    for (unsigned int y = 0; y < 3; y++) {
        for (unsigned int x = 0; x < 5; x++) {
            requireColoursEqual(image.pixel(x, y), Colour(0, 0, 0));
        }
    }
}

// Pixels start at the top left, (0, 0). (3, 2) is column 3, row 2: the bottom row, at index 2 * 5 + 3 = 13.
TEST_CASE("setPixel(3, 2) sets the pixel at column 3, row 2, and the others stay black", "[image]") {
    Image image(5, 3);
    image.setPixel(3, 2, Colour(1, 0, 0));
    for (unsigned int y = 0; y < 3; y++) {
        for (unsigned int x = 0; x < 5; x++) {
            if (x == 3 && y == 2) {
                requireColoursEqual(image.pixel(x, y), Colour(1, 0, 0));
            } else {
                requireColoursEqual(image.pixel(x, y), Colour(0, 0, 0));
            }
        }
    }
}

// (4, 0) is the top right, at index 4. With index y * height + x instead, (4, 0) and (1, 1) would collide.
TEST_CASE("setting the top-right pixel changes that pixel only", "[image]") {
    Image image(5, 3);
    image.setPixel(4, 0, Colour(1, 0, 0));
    for (unsigned int y = 0; y < 3; y++) {
        for (unsigned int x = 0; x < 5; x++) {
            if (x == 4 && y == 0) {
                requireColoursEqual(image.pixel(x, y), Colour(1, 0, 0));
            } else {
                requireColoursEqual(image.pixel(x, y), Colour(0, 0, 0));
            }
        }
    }
}
