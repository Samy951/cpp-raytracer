#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/flat_shader.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

// One triangle for every test, in the plane z = 5: A = (-2, -2, 5), B = (2, -2, 5), C = (0, 2, 5).
// Möller-Trumbore, by hand, with e1 = B - A = (4, 0, 0) and e2 = C - A = (2, 4, 0):
// P = A + u e1 + v e2, a hit when u >= 0, v >= 0 and u + v <= 1, and t > 0.
static Triangle triangleAt(double z, std::shared_ptr<Material> material) {
    return Triangle(Vector(-2, -2, z), Vector(2, -2, z), Vector(0, 2, z), std::move(material));
}

static std::shared_ptr<Material> blue() {
    return std::make_shared<FlatShader>(Colour(0, 0, 1));
}

// The camera's ray: O = (0, 0, -1), D = (0, 0, 1). p = D x e2 = (-4, 2, 0), det = e1 . p = -16,
// s = O - A = (2, 2, -6), u = s . p / det = 0.25, q = s x e1 = (0, -24, -8), v = D . q / det = 0.5,
// t = e2 . q / det = 6. P = A + 0.25 e1 + 0.5 e2 = (0, 0, 5).
// e1 x e2 = (0, 0, 16) points away from the eye, so the normal is turned round to face the ray: (0, 0, -1).
TEST_CASE("a ray through a triangle hits it, with the normal facing the ray", "[triangle]") {
    std::shared_ptr<Material> material = blue();
    Triangle triangle = triangleAt(5, material);
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    REQUIRE(hit->material == material.get());
}

// From behind: O = (0, 0, 11), D = (0, 0, -1). det = 16, u = 0.25, v = 0.5, t = 6, the same point.
// e1 x e2 = (0, 0, 1) already faces this ray, so it stays.
TEST_CASE("a triangle seen from behind is hit too, with the normal facing that side", "[triangle]") {
    Triangle triangle = triangleAt(5, blue());
    Ray ray(Vector(0, 0, 11), Vector(0, 0, -1));
    std::optional<HitInfo> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}

// O = (3, 0, -1) reaches the plane at (3, 0, 5), right of the edge BC. s = (5, 2, -6): u = 1, v = 0.5,
// so u + v = 1.5 > 1.
TEST_CASE("a ray that passes beside a triangle misses it", "[triangle]") {
    Triangle triangle = triangleAt(5, blue());
    Ray ray(Vector(3, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

// The triangle at z = -5: s = (2, 2, 4), u = 0.25, v = 0.5, inside, but t = -4: behind the eye.
TEST_CASE("a triangle behind the ray's origin is missed", "[triangle]") {
    Triangle triangle = triangleAt(-5, blue());
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

// D = (1, 0, 0) lies in the triangle's plane: p = D x e2 = (0, 0, 4), det = e1 . p = 0.
TEST_CASE("a ray parallel to a triangle misses it", "[triangle]") {
    Triangle triangle = triangleAt(5, blue());
    Ray ray(Vector(-5, 0, 5), Vector(1, 0, 0));
    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
