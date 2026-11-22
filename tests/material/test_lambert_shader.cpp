#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "test_helpers.h"

// An orange surface at the origin, facing the eye: N = (0, 0, -1). The direction to the light is
// (light - point) normalised, and the colour is scaled by N . L, never below 0.
static HitInfo hitFacingTheEye() {
    return HitInfo{1, Vector(0, 0, 0), Vector(0, 0, -1), nullptr};
}

TEST_CASE("a surface facing the light gets its whole colour", "[material]") {
    LambertShader shader(Colour(1, 0.5, 0));
    Light light(Vector(0, 0, -10), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(1, 0.5, 0));
}

// L = (6, 0, -8) / 10 = (0.6, 0, -0.8), so N . L = 0.8: the 3-4-5 triangle.
TEST_CASE("a surface lit at an angle gets the cosine of that angle", "[material]") {
    LambertShader shader(Colour(1, 0.5, 0));
    Light light(Vector(6, 0, -8), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(0.8, 0.4, 0));
}

// L = (1, 0, 0): N . L = 0.
TEST_CASE("a surface the light grazes is black", "[material]") {
    LambertShader shader(Colour(1, 0.5, 0));
    Light light(Vector(10, 0, 0), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(0, 0, 0));
}

// L = (0, 0, 1): N . L = -1, kept at 0.
TEST_CASE("a surface facing away from the light is black, not negative", "[material]") {
    LambertShader shader(Colour(1, 0.5, 0));
    Light light(Vector(0, 0, 10), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(0, 0, 0));
}

// The direction to the light depends on where the surface is hit: from (0, 0, 4) to (0, 0, -6) is (0, 0, -1).
TEST_CASE("the direction to the light starts at the hit point", "[material]") {
    LambertShader shader(Colour(1, 0.5, 0));
    HitInfo hit{5, Vector(0, 0, 4), Vector(0, 0, -1), nullptr};
    Light light(Vector(0, 0, -6), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hit, light), Colour(1, 0.5, 0));
}
