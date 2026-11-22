#include "geometry/sphere.h"

#include <cmath>
#include <utility>

Sphere::Sphere(const Vector& centre, double radius, std::shared_ptr<Material> material)
    : _centre(centre), _radius(radius), _material(std::move(material)) {}

Vector Sphere::centre() const { return _centre; }
double Sphere::radius() const { return _radius; }

// |O + tD - C| = r gives a t^2 + b t + c = 0, with L = O - C.
std::optional<HitInfo> Sphere::hit(const Ray& ray) const {
    Vector O = ray.origin();
    Vector D = ray.direction();
    Vector L = O - _centre;
    double a = D.dot(D);
    double b = 2.0 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;
    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return std::nullopt;
    }
    // t1 <= t2. Negative t are behind the ray's origin and ignored: the closest one in front is
    // t1, or t2 when the ray starts inside the sphere.
    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double t2 = (-b + std::sqrt(discriminant)) / (2.0 * a);
    double t;
    if (t1 > 0.0) {
        t = t1;
    } else if (t2 > 0.0) {
        t = t2;
    } else {
        return std::nullopt;
    }
    Vector point = ray.at(t);
    // P - C has the length of the radius, so dividing by the radius gives a unit normal, pointing out.
    Vector normal = (point - _centre) * (1.0 / _radius);
    return HitInfo{t, point, normal, _material.get()};
}
