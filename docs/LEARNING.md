# Milestone 1: the engine loop

## What is an engine?

An engine is reusable policy and infrastructure; a game is content and rules. `Application`,
`Renderer`, `Input`, collision helpers, and `Scene` belong to the engine. The green player and gray
walls belong to the sandbox. Keeping this dependency direction clean is what lets several future
games reuse the same engine.

## Why use a fixed update?

Rendering speed changes with the computer and display. Physics should not. The engine accumulates
real time and advances gameplay in equal 1/120-second steps. This makes collision behavior more
stable and is a useful foundation for deterministic simulations.

The renderer still runs whenever SDL asks for a frame. The `interpolation` value passed to a scene
describes how far the renderer is between two fixed updates; the sandbox does not need it yet.

## Why SDL callbacks?

Desktop programs can own a blocking `while` loop, but browsers own their event loop. SDL 3's app
callbacks let SDL call our initialize, event, iterate, and quit functions. The same lifecycle maps
to Windows, Android, and Emscripten without platform-specific game code.

## Where is memory management?

It is already present:

- stack values own small math and collision data;
- `std::unique_ptr` gives the application exclusive ownership of its scene;
- destructors release SDL resources;
- copying resource owners is disabled.

A custom allocator would add complexity without evidence that allocation is a performance problem.
We will profile first. Object pools may later make sense for bullets and particles because their
lifetime pattern is known and repetitive.

## Why plain AABB collision first?

An axis-aligned bounding box is cheap, understandable, and enough for walls, pickups, bullets, and
many top-down enemies. More advanced shapes or a library such as Box2D should earn their place from
game requirements. For this shooter, a light custom collision layer may remain the better fit.

## Exercise

Change `playerSpeed` in `sandbox/src/SandboxScene.cpp`, rebuild, and observe how fixed updates keep
movement smooth. Then add another wall to the `walls_` array and watch the debug outline confirm its
collision bounds.

