#include "geometry/sphere.h"

#include <cmath>

Sphere::Sphere(const Vector& centre, double radius, const Colour& colour)
    : _centre(centre), _radius(radius), _colour(colour) {}

Colour Sphere::colour() const { return _colour; }

// |O + tD - C| = r gives a t^2 + b t + c = 0, with L = O - C.
bool Sphere::isHitBy(const Ray& ray) const {
    Vector O = ray.origin();
    Vector D = ray.direction();
    Vector L = O - _centre;
    double a = D.dot(D);
    double b = 2.0 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;
    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return false;
    }
    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double t2 = (-b + std::sqrt(discriminant)) / (2.0 * a);
    return t1 > 0.0 || t2 > 0.0;
}
