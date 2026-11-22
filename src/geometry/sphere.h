#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "math/vector.h"

class Sphere {
  public:
    Sphere(const Vector& centre, double radius, const Colour& colour);

    Colour colour() const;
    // True when the ray meets the sphere in front of its origin (t > 0).
    bool isHitBy(const Ray& ray) const;

  private:
    Vector _centre;
    double _radius;
    Colour _colour;
};
