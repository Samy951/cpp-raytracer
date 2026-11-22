#pragma once

#include <optional>

#include "geometry/hit_info.h"
#include "geometry/ray.h"

// Anything a ray can hit. The renderer only knows a Shape, so a new shape doesn't change the render loop.
class Shape {
  public:
    virtual ~Shape() = default;
    // Every shape gives its nearest hit in front of the ray's origin, with t > 0 and a unit normal, or nothing.
    virtual std::optional<HitInfo> hit(const Ray& ray) const = 0;
};
