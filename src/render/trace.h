#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "scene/scene.h"

// The colour seen along one ray: the nearest hit, shaded by its material with the sun, or black when it hits nothing.
Colour trace(const Ray& ray, const Scene& scene);
