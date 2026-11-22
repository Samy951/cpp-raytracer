#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "scene/scene.h"
#include "test_helpers.h"

// The one pixel of a 1 by 1 image is the centre of the screen.
TEST_CASE("in a 1 by 1 image, the ray goes from the eye to the screen centre", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);
    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("in a 1 by 1 image, the ray has direction screen centre - eye", "[camera]") {
    Camera camera(Vector(1, 2, -1), Vector(4, 6, -1), 2);
    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);
    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}

// The screen is 5 wide, and the image 5 columns by 3 rows: one pixel is 1 across.
TEST_CASE("the centre pixel (2, 1) has direction (0, 0, 1)", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(2, 1, 5, 3);
    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("the top-right pixel (4, 0) has direction (2, 1, 1)", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(4, 0, 5, 3);
    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(2, 1, 1));
}

// The eye is behind the screen, so every ray goes forward: z is +1, not -1.
TEST_CASE("the bottom-left pixel (0, 2) has direction (-2, -1, 1)", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Ray ray = camera.rayThroughPixel(0, 2, 5, 3);
    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(-2, -1, 1));
}

// A different pixel size: a screen 2 wide and an image 512 by 256, so one pixel is 2 / 512 = 1/256 across.
// All the values are multiples of 1/512, exact in a double.
TEST_CASE("with a screen 2 wide and a 512 by 256 image, the corners' rays", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    // Top left: x = (0.5 - 256) / 256, y = (128 - 0.5) / 256.
    requireVectorsEqual(camera.rayThroughPixel(0, 0, 512, 256).direction(), Vector(-0.998046875, 0.498046875, 1));
    // Bottom right: x = (511.5 - 256) / 256, y = (128 - 255.5) / 256.
    requireVectorsEqual(camera.rayThroughPixel(511, 255, 512, 256).direction(), Vector(0.998046875, -0.498046875, 1));
}

TEST_CASE("with a screen 2 wide and a 512 by 256 image, the pixel just below and right of the centre", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    // x = 0.5 / 256, y = -0.5 / 256: half a pixel from the centre of the screen, each way.
    requireVectorsEqual(camera.rayThroughPixel(256, 128, 512, 256).direction(), Vector(0.001953125, -0.001953125, 1));
}

TEST_CASE("render gives an image of the size asked for", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Scene scene(Light(Vector(0, 0, -2), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, std::make_shared<LambertShader>(Colour(1, 0, 0))));
    Image image = camera.render(scene, 5, 3);
    REQUIRE(image.width() == 5u);
    REQUIRE(image.height() == 3u);
}

// A ray hits when its direction (x, y, 1) has x^2 + y^2 + 1 <= 2: the centre and its four neighbours.
// 'O' is hit at (0, 0, 1) with N = (0, 0, -1), and the light at (0, 0, -2) is straight ahead: N . L = 1.
// '#' is hit at, for example, (3, 0, 2) with N = (0.6, 0, -0.8), and L = (-3, 0, -4) / 5: N . L = 0.28.
TEST_CASE("render shades the pixels whose ray hits the sphere: a plus", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Scene scene(Light(Vector(0, 0, -2), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, std::make_shared<LambertShader>(Colour(1, 0, 0))));
    Image image = camera.render(scene, 5, 3);
    std::vector<std::string> expected = {
        "..#..",
        ".#O#.",
        "..#..",
    };
    for (unsigned int y = 0; y < 3; y++) {
        for (unsigned int x = 0; x < 5; x++) {
            if (expected[y][x] == 'O') {
                requireColoursEqual(image.pixel(x, y), Colour(1, 0, 0));
            } else if (expected[y][x] == '#') {
                requireColoursEqual(image.pixel(x, y), Colour(0.28, 0, 0));
            } else {
                requireColoursEqual(image.pixel(x, y), Colour(0, 0, 0));
            }
        }
    }
}
