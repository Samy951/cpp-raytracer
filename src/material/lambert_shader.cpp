#include "material/lambert_shader.h"

#include <algorithm>

LambertShader::LambertShader(const Colour& colour) : _colour(colour) {}

Colour LambertShader::shade(const HitInfo& hit, const Light& light) const {
    Vector toLight = (light.position() - hit.point).normalised();
    // A negative cosine means the light is behind the surface: it gets none, not a negative amount.
    double brightness = std::max(0.0, hit.normal.dot(toLight));
    return brightness * _colour;
}
