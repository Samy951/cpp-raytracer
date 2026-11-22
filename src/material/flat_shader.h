#pragma once

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/material.h"

// A surface that ignores the light: always the same colour.
class FlatShader : public Material {
  public:
    explicit FlatShader(const Colour& colour);

    Colour shade(const HitInfo& hit, const Light& light) const override;

  private:
    Colour _colour;
};
