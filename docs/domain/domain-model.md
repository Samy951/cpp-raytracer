# Domain model

The concepts of the client's domain, what each one holds, and how they relate. It follows the client's words: the eye sends one ray through each pixel, finds the nearest thing the ray hits, and colours the pixel by how that surface takes the sun's light.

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
        at(t)
    }
    class Camera {
        eye: Vector
        screenCentre: Vector
        screenWidth
        rayThroughPixel(column, row, width, height)
        render(scene, width, height)
    }
    class Scene {
        toLight: Vector
        add(shape)
        nearestHit(ray)
    }
    class Shape {
        <<interface>>
        hit(ray)
    }
    class Sphere {
        centre: Vector
        radius
    }
    class Plane {
        point: Vector
        normal: Vector
    }
    class Hit {
        t
        point: Vector
        normal: Vector
    }
    class Material {
        shade(normal, toLight)
    }
    class Colour {
        r
        g
        b
        scale(t)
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
    Camera ..> Scene : renders
    Camera ..> Image : renders into
    Scene "1" *-- "*" Shape : owns
    Shape <|.. Sphere
    Shape <|.. Plane
    Sphere "1" --> "1" Material : has
    Plane "1" --> "1" Material : has
    Shape ..> Hit : gives, or nothing
    Hit "1" --> "1" Material : of the shape hit
    Material "1" --> "1" Colour : has
    Image "1" --> "*" Colour : one per pixel
    ImageSaver <|.. PngSaver
    ImageSaver ..> Image : saves
```

On the links, 1 means one and * means many. The filled diamond means the scene owns its shapes. Vector is the one box that shows its operations, because here the operations are part of the domain: they are the maths.

## Who colours the pixel?

`trace(ray, scene)`. The scene gives the nearest hit among all its shapes. If there is none, the pixel is black. Otherwise, the material of the shape that was hit shades it with Lambert's law: its colour times the cosine of the angle between the normal and the direction towards the sun, never below 0. The camera calls `trace` once for every pixel.

## Decisions

- A colour is not a vector: [ADR 7](../adr/0007-colour-class.md).
- An image doesn't save itself: a saver saves it, and PNG is one kind of saver: [ADR 8](../adr/0008-png-output.md).
- Coordinates and pixel order: [ADR 9](../adr/0009-coordinates.md).
- A shape has a material, and every shape shares one interface: [ADR 10](../adr/0010-shape-has-material.md).
