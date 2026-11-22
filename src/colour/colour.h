#pragma once

// A colour, as red, green and blue amounts from 0 (none) to 1 (full). A class of its own, not a Vector: see ADR 7.
class Colour {
  public:
    Colour(double r, double g, double b);

    double r() const;
    double g() const;
    double b() const;

  private:
    double _r;
    double _g;
    double _b;
};

// Scales each of r, g and b, with the number on the left: 0.5 * colour. Used to darken a surface in the shade.
Colour operator*(double t, const Colour& colour);
