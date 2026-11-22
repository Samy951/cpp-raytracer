# Domain model

The concepts of the client's domain, what each one holds, and how they relate. It follows the client's words: the eye sends one ray through each pixel, finds what the ray hits, and colours the pixel.

```mermaid
classDiagram
    class Vector {
        x
        y
        z
        +(other)
        -(other)
        scale(t)
        dot(other)
        length()
        normalised()
    }
    class Ray {
        origin: Vector
        direction: Vector
    }
    class Sphere {
        centre: Vector
        radius
        colour: Colour
        isHitBy(ray)
    }
    class Camera {
        eye: Vector
        screenCentre: Vector
        screenWidth
        rayThroughPixel(column, row, width, height)
        render(sphere, width, height)
    }
    class Colour {
        r
        g
        b
    }
    class Image {
        width
        height
        pixel(column, row)
        setPixel(column, row, colour)
    }
    class ImageSaver {
        <<interface>>
        save(image, path)
    }
    class PngSaver

    Camera "1" --> "*" Ray : sends, one per pixel
    Camera ..> Image : renders into
    Ray ..> Sphere : hits, or misses
    Sphere "1" --> "1" Colour : has
    Image "1" --> "*" Colour : one per pixel
    ImageSaver <|.. PngSaver
    ImageSaver ..> Image : saves
```

On the links, 1 means one and * means many. Vector is the one box that shows its operations, because here the operations are part of the domain: they are the maths.

## Decisions

- **Who colours the pixel?** `trace(ray, sphere)`: the sphere's colour when the ray hits it, black otherwise. The camera calls it for every pixel.
- A colour is not a vector: [ADR 7](../adr/0007-colour-class.md).
- An image doesn't save itself: a saver saves it, and PNG is one kind of saver: [ADR 8](../adr/0008-png-output.md).
- Coordinates and pixel order: [ADR 9](../adr/0009-coordinates.md).
