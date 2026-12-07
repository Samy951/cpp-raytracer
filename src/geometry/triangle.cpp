#include "geometry/triangle.h"

#include <utility>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<Material> material)
    : _a(a), _b(b), _c(c), _material(std::move(material)) {}

// Möller-Trumbore: solve O + tD = A + u (B - A) + v (C - A) for t, u and v.
// The point is inside the triangle when u >= 0, v >= 0 and u + v <= 1.
std::optional<HitInfo> Triangle::hit(const Ray& ray) const {
    Vector e1 = _b - _a;
    Vector e2 = _c - _a;
    Vector p = ray.direction().cross(e2);
    double det = e1.dot(p);
    if (det == 0.0) {
        // The ray is parallel to the triangle's plane.
        return std::nullopt;
    }
    Vector s = ray.origin() - _a;
    double u = s.dot(p) / det;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }
    Vector q = s.cross(e1);
    double v = ray.direction().dot(q) / det;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }
    double t = e2.dot(q) / det;
    if (t <= 0.0) {
        // The triangle is behind the ray's origin.
        return std::nullopt;
    }
    // Seen from either side: turn the normal round when it points the same way as the ray.
    Vector normal = e1.cross(e2).normalised();
    if (normal.dot(ray.direction()) > 0.0) {
        normal = -1.0 * normal;
    }
    return HitInfo{t, ray.at(t), normal, _material.get()};
}
