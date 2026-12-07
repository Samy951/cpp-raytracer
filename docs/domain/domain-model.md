# Domain model

The concepts of the client's domain, what each one holds, and how they relate. It follows the client's words: the eye sends one ray through each pixel, finds the nearest thing the ray hits, and colours the pixel by how that surface takes the light.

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
        rayThroughPixel(x, y, width, height)
        render(scene, width, height)
    }
    class Scene {
        add(shape)
        nearestHit(ray)
    }
    class Light {
        position: Vector
        colour: Colour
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
    class Triangle {
        a: Vector
        b: Vector
        c: Vector
    }
    class HitInfo {
        t
        point: Vector
        normal: Vector
    }
    class Material {
        <<interface>>
        shade(hit, light)
    }
    class FlatShader {
        colour: Colour
    }
    class LambertShader {
        colour: Colour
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
        pixel(x, y)
        setPixel(x, y, colour)
    }
    class ImageSaver {
        <<interface>>
        save(image, path)
    }
    class PngSaver
    class JpegSaver

    Camera "1" --> "*" Ray : sends, one per pixel
    Camera ..> Scene : renders
    Camera ..> Image : renders into
    Scene "1" *-- "*" Shape : owns
    Scene "1" --> "1" Light : is lit by
    Shape <|.. Sphere
    Shape <|.. Plane
    Shape <|.. Triangle
    Sphere "*" --> "1" Material : has
    Plane "*" --> "1" Material : has
    Triangle "*" --> "1" Material : has
    Shape ..> HitInfo : gives, or nothing
    HitInfo "*" --> "1" Material : of the shape hit
    Material <|.. FlatShader
    Material <|.. LambertShader
    Image "1" --> "*" Colour : one per pixel
    ImageSaver <|.. PngSaver
    ImageSaver <|.. JpegSaver
    ImageSaver ..> Image : saves
```

A triangle is three corners and a material, like any other shape: the partner studios build their meshes out of them. Its normal faces the ray that hits it, so it can be seen from both sides. `main` saves the picture with a `JpegSaver`, for the client's preview tool.

On the links, 1 means one and * means many. The filled diamond means the scene owns its shapes. Several shapes can share one material. Vector is the one box that shows its operations, because here the operations are part of the domain: they are the maths.

## Who colours the pixel?

`trace(ray, scene)`. The scene gives the nearest hit among all its shapes. If there is none, the pixel is black. Otherwise, the material of the shape that was hit shades it with the scene's light. A `LambertShader` gives its colour times the cosine of the angle between the normal and the direction towards the light, never below 0. A `FlatShader` always gives its colour. The camera calls `trace` once for every pixel.

## Decisions

- A colour is not a vector: [ADR 7](../adr/0007-colour-class.md).
- An image doesn't save itself: a saver saves it, and PNG is one kind of saver: [ADR 8](../adr/0008-png-output.md).
- Coordinates and pixel order: [ADR 9](../adr/0009-coordinates.md).
- A shape has a material, and a material is a strategy: [ADR 10](../adr/0010-shape-has-material.md).
- The scene is lit by one point light: [ADR 11](../adr/0011-point-light.md).
- JPEG files are written with stb_image_write: [ADR 12](../adr/0012-jpeg-output.md).
