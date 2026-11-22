# 11. The scene is lit by one point light

## Context

To shade a surface, a material needs the direction from the hit point towards the light. The client's picture is a ball on a floor, lit by the sun. We need to decide what a light is in our code.

We considered:

- **A direction only**, the same everywhere, like the sun: simple, and every point gets the same direction towards the light.
- **A point light**: a position and a colour. The direction towards the light is worked out from each hit point, so a light can be near the scene, like a lamp, or far away, like the sun.

## Decision

A `Light` is a point light, with a private position and a private colour, and the accessors `position()` and `colour()`. A `Scene` holds one light. A shader works out the direction towards the light as `(light.position() - hit.point).normalised()`. In `main`, the light stands far away, up, to the left and behind the eye, so that it acts like the sun.

## Status

Proposed

## Consequences

- One class covers both a lamp near the scene and a sun far away.
- The direction towards the light is computed for every hit, which costs one subtraction and one normalisation per pixel.
- In tests, the light's position must be chosen from the hit point so that the direction comes out exact: for example, a hit at (0, 0, 4) and a light at (6, 0, −4) give (0.6, 0, −0.8).
- A far-away point light only approximates the sun: its direction still changes very slightly across the floor.
- The light's colour is stored but not used by the shaders yet. A scene has only one light, and there are no shadows.
