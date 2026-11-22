#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "math/vector.h"

// Everything in the world: the shapes, which the scene owns, and the direction towards the sun.
class Scene {
  public:
    // toLight may have any length: the scene keeps it as a unit vector.
    explicit Scene(const Vector& toLight);

    void add(std::unique_ptr<Shape> shape);
    Vector toLight() const;
    // The hit with the smallest t among all the shapes, or nothing.
    std::optional<Hit> nearestHit(const Ray& ray) const;

  private:
    Vector _toLight;
    std::vector<std::unique_ptr<Shape>> _shapes;
};
