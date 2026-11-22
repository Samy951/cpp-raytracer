#pragma once

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "math/vector.h"

// A pinhole camera: an eye, and a flat screen in front of it, facing +z. See ADR 9 for the coordinates.
class Camera {
  public:
    Camera(const Vector& eye, const Vector& screenCentre, double screenWidth);

    // The ray from the eye through the centre of a pixel. Pixels are counted from the top left.
    Ray rayThroughPixel(int column, int row, int width, int height) const;
    Image render(const Sphere& sphere, int width, int height) const;

  private:
    Vector _eye;
    Vector _screenCentre;
    double _screenWidth;
};
