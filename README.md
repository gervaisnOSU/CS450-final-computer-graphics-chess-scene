# CS450 Final Project - Interactive 3D Chess Scene

A real-time 3D chess scene developed in C++ and OpenGL showcasing modern graphics programming techniques including custom shaders, dynamic lighting, hierarchical transformations, texture mapping, object loading, animation systems, and Uniform Buffer Objects (UBOs).

## Demo Video

https://media.oregonstate.edu/media/t/1_9ueo0dsw

## Features

### Custom GLSL Shader Programs

#### Sun Shader (`sun.vert` / `sun.frag`)
- Dedicated shader for rendering the animated sun
- Procedurally animates texture coordinates using sine and cosine functions
- Uses shared camera data provided through a Uniform Buffer Object (UBO)

#### Blinn-Phong Shader (`blinn_phong.vert` / `blinn_phong.frag`)
- Handles rendering for all scene objects
- Performs ambient, diffuse, and specular lighting calculations
- Supports texture mapping and distance attenuation
- Uses shared lighting data through a Light UBO

### Real-Time Lighting

- Ambient lighting
- Diffuse lighting
- Specular highlights
- Distance attenuation
- Dynamic light positioning

### Object Loading

- Chess Board
- King
- Queen
- Bishop
- Knight
- Pawn
- Castle
- Sun Sphere
- Ground Plane

### Texture Mapping

- Chess pieces
- Chess board
- Ground plane
- Sun

### Uniform Buffer Objects (UBOs)

#### Camera UBO
- View Matrix
- Projection Matrix

#### Light UBO
- Position
- Ambient Lighting
- Diffuse Lighting
- Specular Lighting
- Attenuation Values

## Controls

| Control | Action |
|----------|----------|
| W A S D | Camera movement |
| Mouse | Camera look |
| M | Toggle mouse look |
| P | Pause animation |
| Left Shift | Sprint |
| Space | Move upward |
| Left/Right Control | Move downward |
| Left Arrow | Decrease animation speed |
| Right Arrow | Increase animation speed |
| Esc | Exit application |

## Technologies Used

- C++
- OpenGL 4.1
- GLSL
- GLFW
- GLEW
- GLM
- TinyObjLoader

## Building and Running

1. Open the solution in Visual Studio.
2. Build using the x64 configuration.
3. Ensure the Objects and Textures directories remain in the correct locations.
4. Run the executable.

## Author

** Nicholas Gervais **

Oregon State University
CS450 - Computer Graphics
