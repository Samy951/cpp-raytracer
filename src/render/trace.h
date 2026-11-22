#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"

// The colour seen along one ray: the sphere's colour when the ray hits it, black otherwise.
Colour trace(const Ray& ray, const Sphere& sphere);
