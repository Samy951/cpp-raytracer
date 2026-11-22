#include "geometry/plane.h"

Plane::Plane(const Vector& point, const Vector& normal, const Material& material)
    : _point(point), _normal(normal.normalised()), _material(material) {}

// n . (O + tD - Q) = 0 gives t = n . (Q - O) / n . D.
std::optional<Hit> Plane::hit(const Ray& ray) const {
    double nDotD = _normal.dot(ray.direction());
    if (nDotD == 0.0) {
        // The ray is parallel to the plane.
        return std::nullopt;
    }
    double t = _normal.dot(_point - ray.origin()) / nDotD;
    if (t <= 0.0) {
        // The plane is behind the ray's origin.
        return std::nullopt;
    }
    return Hit{t, ray.at(t), _normal, _material};
}
