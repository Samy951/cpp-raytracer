# 10. A shape has a material, and a material is a strategy

## Context

A surface has a shape, which decides where a ray hits it and which way it faces, and a material, which decides how it takes the light. The two change for different reasons: the client wants new shapes for each project, and will want new kinds of surfaces too. We want an extensible way to compute the final colour, as we did for saving images with `ImageSaver`. Before this decision, `Sphere` held its own colour, and the renderer knew only spheres.

We considered:

- **Inheritance**: a class for each combination, such as `RedSphere`, `LambertSphere` or `FlatPlane`. Each new kind of surface would mean a new subclass for every shape, so the number of classes would multiply.
- **Keeping the colour inside each shape**: every shape would repeat the shading code, and a new way of shading would mean editing every shape.
- **Composition, with the Strategy pattern**: each shape holds a material, and the material is an interface with one implementation per way of shading.

## Decision

A shape has a material, and the material is a strategy:

- `Material` is an abstract class with one method, `shade(hit, light)`, which returns a `Colour`.
- `FlatShader` returns its colour, whatever the light.
- `LambertShader` applies Lambert's law: its colour times the dot product of the surface normal and the direction towards the light, never below 0.
- `Sphere` and `Plane` implement the abstract class `Shape`, and each keeps its material in a `std::shared_ptr<Material>`, so that several shapes can share one material.
- A hit returns a `HitInfo`: `t`, the hit point, the normal, and a pointer to the material of the shape hit. `trace` calls `hit.material->shade(hit, light)`, without knowing which shape or which material it is.

## Status

Accepted

## Consequences

- Any shape can take any material: a new shape is one new class, and so is a new way of shading.
- Each shader is tested on its own, with a `HitInfo` and a `Light`, without any shape.
- `trace` and `render` only know `Shape` and `Material`: neither a new shape nor a new shader changes the render loop.
- Materials live on the heap and are shared with `std::shared_ptr`, which is more C++ to understand than a plain value.
- `HitInfo` points to the material without owning it: it must not outlive the shape that was hit. It never does, since `trace` uses it straight away.
- Each hit and each shade goes through a virtual call.
