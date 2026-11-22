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
