#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/plane.h"
#include "geometry/ray.h"
#include "material/flat_shader.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

static std::shared_ptr<Material> green() {
    return std::make_shared<FlatShader>(Colour(0, 1, 0));
}

// The floor, and the line 3x + 4y = 24 of the domain model, in 3D with z = 0.

// t = n . (Q - O) / n . D = (-8) / (-4) = 2.
TEST_CASE("a ray going down hits the floor", "[plane]") {
    std::shared_ptr<Material> material = green();
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), material);
    Ray ray(Vector(0, 8, 0), Vector(3, -4, 0));
    std::optional<HitInfo> hit = floor.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2, tolerance));
    requireVectorsEqual(hit->point, Vector(6, 0, 0));
    requireVectorsEqual(hit->normal, Vector(0, 1, 0));
    REQUIRE(hit->material == material.get());
}

// With n = (3, 4, 0) of length 5: t = 48 / 24 = 2, and the length of n cancels out.
TEST_CASE("a plane gives a unit normal, even when it was made with a longer one", "[plane]") {
    Plane plane(Vector(8, 0, 0), Vector(3, 4, 0), green());
    Ray ray(Vector(-8, 0, 0), Vector(4, 3, 0));
    std::optional<HitInfo> hit = plane.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 6, 0));
    requireVectorsEqual(hit->normal, Vector(0.6, 0.8, 0));
}

// n . D = 0.
TEST_CASE("a ray parallel to a plane misses it", "[plane]") {
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), green());
    Ray ray(Vector(0, 8, 0), Vector(5, 0, 0));
    REQUIRE_FALSE(floor.hit(ray).has_value());
}

// t = -2: the floor is behind a ray going up.
TEST_CASE("a plane behind the ray's origin is missed", "[plane]") {
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), green());
    Ray ray(Vector(0, 8, 0), Vector(3, 4, 0));
    REQUIRE_FALSE(floor.hit(ray).has_value());
}
