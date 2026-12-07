#pragma once

// A vector in 3D: a point, or a direction. x goes right, y up and z forward.
class Vector {
  public:
    Vector(double x, double y, double z);

    double x() const;
    double y() const;
    double z() const;

    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    double dot(const Vector& other) const;
    // The cross product: a vector at right angles to both. Used for a triangle's normal.
    Vector cross(const Vector& other) const;
    double length() const;
    Vector normalised() const;

  private:
    double _x;
    double _y;
    double _z;
};

// Scaling, with the number on either side: 2 * v, or v * 2.
Vector operator*(double t, const Vector& v);
Vector operator*(const Vector& v, double t);
