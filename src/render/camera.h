#pragma once

#include "geometry/ray.h"
#include "image/image.h"
#include "math/vector.h"
#include "scene/scene.h"

// A pinhole camera: an eye, and a flat screen in front of it, facing +z. See ADR 9 for the coordinates.
class Camera {
  public:
    Camera(const Vector& eye, const Vector& screenCentre, double screenWidth);

    // The ray from the eye through the centre of a pixel. Pixels are counted from the top left.
    Ray rayThroughPixel(unsigned int x, unsigned int y, unsigned int width, unsigned int height) const;
    Image render(const Scene& scene, unsigned int width, unsigned int height) const;

  private:
    Vector _eye;
    Vector _screenCentre;
    double _screenWidth;
};
