#include "material/material.h"

#include <algorithm>

Material::Material(const Colour& colour) : _colour(colour) {}

Colour Material::colour() const { return _colour; }

Colour Material::shade(const Vector& normal, const Vector& toLight) const {
    // A negative cosine means the light is behind the surface: it gets none, not a negative amount.
    double brightness = std::max(0.0, normal.dot(toLight));
    return brightness * _colour;
}
