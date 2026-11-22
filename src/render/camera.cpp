#include "render/camera.h"

#include "render/trace.h"

Camera::Camera(const Vector& eye, const Vector& screenCentre, double screenWidth)
    : _eye(eye), _screenCentre(screenCentre), _screenWidth(screenWidth) {}

Ray Camera::rayThroughPixel(unsigned int x, unsigned int y, unsigned int width, unsigned int height) const {
    double pixelSize = _screenWidth / width;
    // + 0.5 reaches the centre of the pixel. The vertical is turned round: rows go down, but y in space goes up.
    double screenX = (x + 0.5 - width / 2.0) * pixelSize;
    double screenY = (height / 2.0 - y - 0.5) * pixelSize;
    Vector pixel = _screenCentre + Vector(screenX, screenY, 0);
    return Ray(_eye, pixel - _eye);
}

Image Camera::render(const Scene& scene, unsigned int width, unsigned int height) const {
    Image image(width, height);
    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            Ray ray = rayThroughPixel(x, y, width, height);
            image.setPixel(x, y, trace(ray, scene));
        }
    }
    return image;
}
