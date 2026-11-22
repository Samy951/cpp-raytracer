#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Sphere : public Shape {
  public:
    // The material can be shared with other shapes.
    Sphere(const Vector& centre, double radius, std::shared_ptr<Material> material);

    Vector centre() const;
    double radius() const;
    std::optional<HitInfo> hit(const Ray& ray) const override;

  private:
    Vector _centre;
    double _radius;
    std::shared_ptr<Material> _material;
};
