# 7. A colour is a class of its own, not a Vector

## Context

A colour is three numbers, red, green and blue, and so is a `Vector`. We could reuse `Vector` for colours and save a class. But the operations don't mean the same thing: the dot product, the length or a normalised colour mean nothing for light, and adding two colours mixes light, which is not adding two directions. And if colours were vectors, the compiler would accept a colour where a direction is expected.

We considered:

- **Reusing `Vector`**, as `using Colour = Vector;`, with `x`, `y` and `z` read as red, green and blue.
- **A `Colour` class that inherits from `Vector`**. It would inherit every operation, including those that mean nothing for a colour.
- **A `Colour` class of its own.**

## Decision

`Colour` is a class of its own, in `src/colour/`, with three private doubles and the accessors `r()`, `g()` and `b()`. It only gets the operations that make sense for light, when a test needs them. For now, a colour is not checked: its values are expected between 0 and 1.

## Status

Accepted

## Consequences

- The compiler refuses a colour where a vector is expected, and the other way round.
- `Colour` has no dot product, length or normalise, so nobody can call them by mistake.
- `Colour` repeats some of `Vector`: three numbers, a constructor and accessors, and later scaling.
- Nothing yet stops a value outside 0 to 1. We haven't decided whether to clamp or refuse such values: lights will add colours past 1, and we'll decide then.
