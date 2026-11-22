# 10. A shape has a material

## Context

A surface has a shape, which decides where a ray hits it and which way it faces, and a material, which decides how it takes the light. The two change for different reasons: the client wants new shapes for each project, and will want new kinds of surfaces too. Before this decision, `Sphere` held its own colour, and the renderer knew only spheres.

We considered:

- **Inheritance**: a class for each combination, such as `RedSphere`, `MattePlane` or `ShinySphere`. Each new material would mean a new subclass for every shape, so the number of classes would multiply.
- **Keeping the colour inside each shape**: every shape would repeat the same shading code, and changing how surfaces take the light would mean editing every shape.
- **Composition**: each shape holds a `Material`, and all shapes share one interface, `Shape`.

## Decision

A shape has a material. `Sphere` and `Plane` each hold a `Material` and implement the abstract class `Shape`, whose one method, `hit`, gives the nearest hit in front of the ray, or nothing. A `Hit` carries the material of the shape that was hit, so that `trace` can shade it without knowing which shape it is. `Material` applies Lambert's law: its colour times the cosine of the angle between the normal and the direction to the light, never below 0. A `Scene` owns the shapes, with `std::unique_ptr`, and holds the direction towards the sun.

## Status

Proposed

## Consequences

- Any shape can take any material: a new shape is one new class, and so is a new material once there are several kinds.
- `Material` is tested on its own, without any shape, and each shape is tested without shading.
- `trace` and `render` only know `Shape`: adding a shape doesn't change the render loop.
- There is only one kind of material for now, so `Material` is a plain class. A second kind, such as a shiny surface, will need an interface for materials, as `Shape` is for shapes.
- A material is copied into every `Hit`. It is small for now, but it would cost more if materials grew large.
- `Shape` is a virtual interface, so each hit goes through a virtual call.
