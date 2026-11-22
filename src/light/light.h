#pragma once

#include "colour/colour.h"
#include "math/vector.h"

// A point light: it shines from one position, in every direction. See ADR 11.
class Light {
  public:
    Light(const Vector& position, const Colour& colour);

    Vector position() const;
    Colour colour() const;

  private:
    Vector _position;
    Colour _colour;
};
