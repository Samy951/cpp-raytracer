#pragma once

#include <vector>

#include "colour/colour.h"

// A grid of colours. Pixel (0, 0) is the top left: x goes right along a row, y goes down. A new image is black.
class Image {
  public:
    Image(unsigned int width, unsigned int height);

    unsigned int width() const;
    unsigned int height() const;
    Colour pixel(unsigned int x, unsigned int y) const;
    void setPixel(unsigned int x, unsigned int y, const Colour& colour);

  private:
    unsigned int index(unsigned int x, unsigned int y) const;

    unsigned int _width;
    unsigned int _height;
    std::vector<Colour> _pixels;
};
