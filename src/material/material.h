#pragma once

#include "colour/colour.h"
#include "math/vector.h"

// How a surface takes the light. A shape has a material: see ADR 10.
class Material {
  public:
    explicit Material(const Colour& colour);

    Colour colour() const;
    // Lambert's law: the colour times the cosine of the angle between the normal and the light, never below 0.
    // normal and toLight must be unit vectors.
    Colour shade(const Vector& normal, const Vector& toLight) const;

  private:
    Colour _colour;
};
