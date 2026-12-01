*This project has been created as part of the 42 curriculum by ynabti, mnazeer.*

# miniRT

## Description

miniRT is a small ray tracer written in C with the MiniLibX.

The program reads a scene file (`.rt`), sends one ray from the camera through each pixel, finds the closest object hit by that ray and computes its color. The image is computed once, then shown in a window.

What it supports:

- three objects: sphere, plane and cylinder (with its two caps)
- a camera with a position, an orientation and a horizontal field of view
- ambient lighting, so an object is never completely black
- one light point with diffuse lighting and hard shadows
- a camera placed inside an object
- a strict parser: any mistake in the scene file prints `Error` and an explicit message, then the program exits cleanly

## Instructions

Requirements: Linux, `cc`, `make` and the X11 headers (`libx11-dev`, `libxext-dev`). The MiniLibX sources are in `minilibx-linux/` and the Makefile builds them.

```
make
./miniRT scenes/minimal.rt
```

Press `ESC` or click the red cross to quit. Makefile rules: `all`, `clean`, `fclean`, `re`.

### Scene file

One element per line. Fields are separated by spaces or tabs. Vectors and colors are written with commas and no spaces (`0,1,0`).

| Element | Example | Fields |
|---|---|---|
| Ambient light | `A 0.2 255,255,255` | ratio in [0,1], color |
| Camera | `C -50,0,20 0,0,1 70` | position, orientation in [-1,1], FOV in ]0,180[ |
| Light | `L -40,0,30 0.7 255,255,255` | position, brightness in [0,1], color (read but not used) |
| Sphere | `sp 0,0,20 20 255,0,0` | center, diameter, color |
| Plane | `pl 0,0,0 0,1,0 255,0,225` | point, normal in [-1,1], color |
| Cylinder | `cy 50,0,20.6 0,0,1 14.2 21.42 10,0,255` | center, axis in [-1,1], diameter, height, color |

Colors are integers in [0,255]. `A` and `C` are required and can appear only once. `L` is optional and can appear only once. The scene needs at least one object. Elements can be written in any order.

Scenes in `scenes/`: `minimal.rt` (the three objects and their shadows), `demo.rt`, `temple.rt`, `saturn.rt`.

## Resources

- Peter Shirley, *Ray Tracing in One Weekend*: https://raytracing.github.io/books/RayTracingInOneWeekend.html
- Scratchapixel, ray-sphere intersection: https://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes/ray-sphere-intersection.html
- Inigo Quilez, ray intersection formulas (capped cylinder): https://iquilezles.org/articles/intersectors/
- Lambertian reflectance (diffuse lighting): https://en.wikipedia.org/wiki/Lambertian_reflectance
- MiniLibX guide: https://harm-smits.github.io/42docs/libs/minilibx

### Use of AI

We used an AI chat assistant:

- to explain the math of the ray-object intersections and of the camera, which we checked against the resources above;
- to help write and then simplify the code of the renderer and of the parser;
- to look for norm errors, memory leaks and parser edge cases, and to write our local test script (invalid scenes, valgrind);
- to proofread this README.

We reviewed and tested every part we kept, and we can explain all of it.
