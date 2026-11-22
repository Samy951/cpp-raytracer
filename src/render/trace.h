#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "scene/scene.h"

// The colour seen along one ray: the nearest hit, shaded by its object's material with the scene's light,
// or black when the ray hits nothing.
Colour trace(const Ray& ray, const Scene& scene);
