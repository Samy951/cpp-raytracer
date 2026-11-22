#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/flat_shader.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

static std::shared_ptr<Material> red() {
    return std::make_shared<FlatShader>(Colour(1, 0, 0));
}

TEST_CASE("a sphere gives back its centre and radius", "[sphere]") {
    Sphere sphere(Vector(0, 0, 9), 5, red());
    requireVectorsEqual(sphere.centre(), Vector(0, 0, 9));
    REQUIRE(sphere.radius() == 5);
}

// The camera's ray: O = (0, 0, -1), D = (0, 0, 1), and spheres of radius 5.

// b = -20, c = 75, discriminant 100: t = 5 or 15. The closest is 5.
TEST_CASE("a ray through the centre of a sphere hits it head on", "[sphere]") {
    std::shared_ptr<Material> material = red();
    Sphere sphere(Vector(0, 0, 9), 5, material);
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = sphere.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 4));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    REQUIRE(hit->material == material.get());
}

// c = 84, discriminant 64: t = 6 or 14. P - C = (-3, 0, -4), divided by the radius.
TEST_CASE("a ray through the side of a sphere hits it at an angle", "[sphere]") {
    Sphere sphere(Vector(3, 0, 9), 5, red());
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = sphere.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(-0.6, 0, -0.8));
}

// b = -4, c = -21, discriminant 100: t = -3, behind the eye and ignored, or 7, in front.
TEST_CASE("a ray that starts inside a sphere hits it on the far side", "[sphere]") {
    Sphere sphere(Vector(0, 0, 1), 5, red());
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = sphere.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(7, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 6));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}

// c = 111, discriminant -44.
TEST_CASE("a ray that passes beside a sphere misses it", "[sphere]") {
    Sphere sphere(Vector(6, 0, 9), 5, red());
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

// t = -15 or -5: both negative, so both behind the eye.
TEST_CASE("a sphere behind the ray's origin is missed", "[sphere]") {
    Sphere sphere(Vector(0, 0, -11), 5, red());
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
}
