# 9. Coordinates: x right, y up, z forward, and pixels from the top left

## Context

Once pixel columns and rows are turned into points in space, everybody has to agree on which way each axis goes, and where pixel (0, 0) is. A single ray doesn't care, but the picture comes out mirrored or upside down if two parts of the code disagree.

The client draws the eye in front of a screen, looking at the scene behind it. Image files, including PNG, store their rows from the top.

We considered:

- **x right, y up, z forward**, away from the eye. The eye at (0, 0, −1) looks towards the screen at z = 0, and a ray goes further into the scene as t grows. This is a left-handed system.
- **x right, y up, and the eye looking along −z**, as *Ray Tracing in One Weekend* does. This is the right-handed system of most maths books and graphics libraries.

## Decision

- Space uses x to the right, y up and z forward, away from the eye.
- Pixels are counted from the top left: column 0 and row 0 is the top-left pixel, columns go right and rows go down, as image files store them.
- `Camera::rayThroughPixel` adds 0.5 to reach the centre of a pixel, and turns y round, because rows go down while y goes up.

## Status

Accepted

## Consequences

- Depth is simply z: the further from the eye, the bigger z.
- The image is stored in the same order as the PNG file, so saving needs no flip.
- Rows and y go in opposite directions, so `rayThroughPixel` must turn y round. A test with an off-centre pixel catches a missing turn.
- Code and formulas from right-handed sources, such as *Ray Tracing in One Weekend*, must be converted, especially cross products, whose sign depends on the handedness.
