#pragma once

#include "math/vector.h"

// A half-line: it starts at origin and goes towards direction. The direction doesn't have to be of length 1.
class Ray {
  public:
    Ray(const Vector& origin, const Vector& direction);

    Vector origin() const;
    Vector direction() const;
    // The point on the ray at t: origin + t * direction.
    Vector at(double t) const;

  private:
    Vector _origin;
    Vector _direction;
};
