#pragma once

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "light/light.h"

// How a surface takes the light: one implementation per kind of surface (the Strategy pattern, as for ImageSaver).
// A shape has a material: see ADR 10.
class Material {
  public:
    virtual ~Material() = default;
    // The colour of the surface at the hit, lit by the light. hit.normal must be a unit vector.
    virtual Colour shade(const HitInfo& hit, const Light& light) const = 0;
};
