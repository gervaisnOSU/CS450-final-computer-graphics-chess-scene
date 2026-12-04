CS450 Final Project - Interactive 3D Chess Scene



A real-time 3D chess scene developed in C++ and OpenGL showcasing modern graphics programming techniques including custom shaders, dynamic lighting, hierarchical transformations, texture mapping, object loading, animation systems, and Uniform Buffer Objects (UBOs).



This project was completed as the final project for Oregon State University's CS450 Computer Graphics course. The scene features a stylized animated chess board rendered using imported OBJ models, custom GLSL shaders, and a moving light source represented by an animated sun.



Demo Video



https://media.oregonstate.edu/media/t/1\_9ueo0dsw



Features

Custom GLSL shader programs

Blinn-Phong lighting with attenuation

Dynamic animated light source

OBJ model loading using TinyObjLoader

Texture mapping

Hierarchical scene construction using matrix stacking

Multiple object animation systems

Uniform Buffer Objects (UBOs)

Interactive first-person camera controls

Adjustable animation speed

Technologies Used

C++

OpenGL 4.1

GLSL

GLFW

GLEW

GLM

TinyObjLoader

Controls

Control	Action

W A S D	Camera movement

Mouse	Camera look

M	Toggle mouse look

P	Pause animation

Left Shift	Sprint

Space	Move upward

Left/Right Control	Move downward

Left Arrow	Decrease animation speed

Right Arrow	Increase animation speed

Esc	Exit application

Technical Highlights

Lighting



Implemented the Blinn-Phong lighting model including ambient, diffuse, and specular lighting calculations, distance attenuation, and a dynamically moving light source represented by the sun.



Object Loading



Imported and rendered multiple chess models using TinyObjLoader. Vertex position, normal, and texture coordinate data are stored in VBOs and organized using VAOs before being sent to the GPU.



Hierarchical Modeling



The chess scene is constructed using parent-child object relationships. Transformations applied to parent objects automatically affect their children, simplifying complex positioning and animation.



Animation



Several independent animation systems were implemented including hovering pieces, oscillating movement, orbital motion, and an animated sun that drives the scene's lighting.



Uniform Buffer Objects



Camera and lighting data are stored in shared Uniform Buffer Objects, allowing multiple shader programs to access common data efficiently while reducing redundant uniform updates.



Building and Running

Open the solution in Visual Studio.

Build the project using the x64 configuration.

Ensure the Objects and Textures directories remain in their expected locations.

Run the generated executable.

Author



Nicholas Gervais



Oregon State University

&#x20;CS450 - Computer Graphics

