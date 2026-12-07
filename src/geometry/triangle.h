#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

// A flat triangle with three corners: the building block of the partner studios' meshes.
// It can be seen from both sides: its normal always faces the ray that hits it.
class Triangle : public Shape {
  public:
    // The material can be shared with other shapes.
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<Material> material);

    std::optional<HitInfo> hit(const Ray& ray) const override;

  private:
    Vector _a;
    Vector _b;
    Vector _c;
    std::shared_ptr<Material> _material;
};
