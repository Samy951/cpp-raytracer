#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/flat_shader.h"
#include "math/vector.h"
#include "test_helpers.h"

// A hit on a surface at the origin, facing the eye. The flat shader doesn't need the material pointer.
static HitInfo hitFacingTheEye() {
    return HitInfo{1, Vector(0, 0, 0), Vector(0, 0, -1), nullptr};
}

TEST_CASE("a flat shader gives its colour when the light faces the surface", "[material]") {
    FlatShader shader(Colour(1, 0.5, 0));
    Light light(Vector(0, 0, -10), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(1, 0.5, 0));
}

TEST_CASE("a flat shader gives its colour even when the light is behind the surface", "[material]") {
    FlatShader shader(Colour(1, 0.5, 0));
    Light light(Vector(0, 0, 10), Colour(1, 1, 1));
    requireColoursEqual(shader.shade(hitFacingTheEye(), light), Colour(1, 0.5, 0));
}
