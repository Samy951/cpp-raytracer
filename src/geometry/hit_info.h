#pragma once

#include "math/vector.h"

class Material;

// Where a ray meets a surface: how far along the ray (t), the hit point, the unit normal there,
// and the material of the object, for shading. The object owns its material: this is only a pointer to it.
struct HitInfo {
    double t;
    Vector point;
    Vector normal;
    const Material* material;
};
