#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

// An infinite flat surface: every point P with normal . (P - point) = 0, such as the floor.
class Plane : public Shape {
  public:
    // The normal may have any length: the plane keeps it as a unit vector.
    Plane(const Vector& point, const Vector& normal, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

  private:
    Vector _point;
    Vector _normal;
    Material _material;
};
