#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/plane.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "light/light.h"
#include "material/flat_shader.h"
#include "material/material.h"
#include "math/vector.h"
#include "scene/scene.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

static Light lightBehindTheEye() {
    return Light(Vector(0, 0, -10), Colour(1, 1, 1));
}

TEST_CASE("a scene gives back its light", "[scene]") {
    Scene scene(Light(Vector(-1, 2, -3), Colour(1, 0.5, 0)));
    requireVectorsEqual(scene.light().position(), Vector(-1, 2, -3));
    requireColoursEqual(scene.light().colour(), Colour(1, 0.5, 0));
}

// The ray hits the red sphere at t = 5. A blue wall at z = 2 is hit at t = 3, one at z = 20 at t = 21.
TEST_CASE("the nearest hit wins, when it is the shape added last", "[scene]") {
    std::shared_ptr<Material> red = std::make_shared<FlatShader>(Colour(1, 0, 0));
    std::shared_ptr<Material> blue = std::make_shared<FlatShader>(Colour(0, 0, 1));
    Scene scene(lightBehindTheEye());
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, red));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 2), Vector(0, 0, -1), blue));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = scene.nearestHit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(3, tolerance));
    REQUIRE(hit->material == blue.get());
}

TEST_CASE("the nearest hit wins, when it is the shape added first", "[scene]") {
    std::shared_ptr<Material> red = std::make_shared<FlatShader>(Colour(1, 0, 0));
    std::shared_ptr<Material> blue = std::make_shared<FlatShader>(Colour(0, 0, 1));
    Scene scene(lightBehindTheEye());
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, red));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 20), Vector(0, 0, -1), blue));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<HitInfo> hit = scene.nearestHit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    REQUIRE(hit->material == red.get());
}

TEST_CASE("a ray that misses every shape hits nothing", "[scene]") {
    Scene scene(lightBehindTheEye());
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, std::make_shared<FlatShader>(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(scene.nearestHit(ray).has_value());
}
