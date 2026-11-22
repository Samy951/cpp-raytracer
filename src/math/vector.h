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
    double length() const;
    Vector normalised() const;

  private:
    double _x;
    double _y;
    double _z;
};

// Scaling, with the number on the left as in the maths: 2 * v.
Vector operator*(double t, const Vector& v);
