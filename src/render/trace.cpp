#include "render/trace.h"

#include <optional>

#include "geometry/hit_info.h"
#include "material/material.h"

Colour trace(const Ray& ray, const Scene& scene) {
    std::optional<HitInfo> hit = scene.nearestHit(ray);
    if (!hit) {
        // No valid hit: nothing to shade.
        return Colour(0, 0, 0);
    }
    return hit->material->shade(*hit, scene.light());
}
