#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "light/light.h"
#include "material/flat_shader.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

// The camera's ray, O = (0, 0, -1) and D = (0, 0, 1), hits the sphere at (0, 0, 9) at P = (0, 0, 4), N = (0, 0, -1).
static const Ray cameraRay(Vector(0, 0, -1), Vector(0, 0, 1));

static std::shared_ptr<Material> lambertRed() {
    return std::make_shared<LambertShader>(Colour(1, 0, 0));
}

// From P = (0, 0, 4) to the light at (0, 0, -6): (0, 0, -10), so L = (0, 0, -1) and N . L = 1.
TEST_CASE("trace gives the whole colour when the light faces the hit", "[trace]") {
    Scene scene(Light(Vector(0, 0, -6), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, lambertRed()));
    requireColoursEqual(trace(cameraRay, scene), Colour(1, 0, 0));
}

// From P = (0, 0, 4) to the light at (6, 0, -4): (6, 0, -8), so L = (0.6, 0, -0.8) and N . L = 0.8.
TEST_CASE("trace shades the sphere with the light at an angle", "[trace]") {
    Scene scene(Light(Vector(6, 0, -4), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, lambertRed()));
    requireColoursEqual(trace(cameraRay, scene), Colour(0.8, 0, 0));
}

// The sphere at (3, 0, 9) is hit at P = (0, 0, 5) with N = (-0.6, 0, -0.8). The light at (0, 0, -5) gives
// L = (0, 0, -1), so N . L = 0.8.
TEST_CASE("trace uses the normal where the ray hits", "[trace]") {
    Scene scene(Light(Vector(0, 0, -5), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(3, 0, 9), 5, lambertRed()));
    requireColoursEqual(trace(cameraRay, scene), Colour(0.8, 0, 0));
}

TEST_CASE("trace gives black when the ray misses", "[trace]") {
    Scene scene(Light(Vector(0, 0, -6), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, lambertRed()));
    requireColoursEqual(trace(cameraRay, scene), Colour(0, 0, 0));
}

// With the light behind the sphere, Lambert would give black: the flat shader still gives its colour.
TEST_CASE("trace lets the material of the shape hit decide the colour", "[trace]") {
    Scene scene(Light(Vector(0, 0, 20), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, std::make_shared<FlatShader>(Colour(0, 1, 0))));
    requireColoursEqual(trace(cameraRay, scene), Colour(0, 1, 0));
}
