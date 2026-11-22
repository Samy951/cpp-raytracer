#pragma once

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/material.h"

// A matte surface, shaded with Lambert's law: its colour times the cosine of the angle between the normal
// and the direction towards the light, never below 0.
class LambertShader : public Material {
  public:
    explicit LambertShader(const Colour& colour);

    Colour shade(const HitInfo& hit, const Light& light) const override;

  private:
    Colour _colour;
};
