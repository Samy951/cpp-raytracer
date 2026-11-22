#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

// An infinite flat surface: every point P with normal . (P - point) = 0, such as the floor.
class Plane : public Shape {
  public:
    // The normal may have any length: the plane keeps it as a unit vector. The material can be shared.
    Plane(const Vector& point, const Vector& normal, std::shared_ptr<Material> material);

    std::optional<HitInfo> hit(const Ray& ray) const override;

  private:
    Vector _point;
    Vector _normal;
    std::shared_ptr<Material> _material;
};
