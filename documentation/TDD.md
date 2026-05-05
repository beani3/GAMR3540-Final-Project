#### De Montfort Univerity - P2802744
# 2D Renderer with Demonstration TDD
## Contents
- [2D Renderer with Demonstration TDD](#2d-renderer-with-demonstration-tdd)
  - [Contents](#contents)
  - [Technical Goals](#technical-goals)
  - [Technical Risks](#technical-risks)
  - [Code Style Guidelines](#code-style-guidelines)
    - [Naming Rules](#naming-rules)
      - [Indentation](#indentation)
      - [Iterator Variables](#iterator-variables)
      - [Static and Member Variables](#static-and-member-variables)
      - [Whitespace](#whitespace)
      - [Comments](#comments)
    - [Variables](#variables)
    - [Conditionals](#conditionals)
    - [Classes and Structs](#classes-and-structs)
  - [External Libraries](#external-libraries)
  - [How Data Flows](#how-data-flows)
    - [CPU-Side](#cpu-side)
    - [GPU-Side](#gpu-side)
    - [Programmable Vertex Pulling and SSBOs](#programmable-vertex-pulling-and-ssbos)
    - [Bindless Textures](#bindless-textures)
  - [Code Orgainisation Overview (UML)](#code-orgainisation-overview-uml)
  - [Bibliography](#bibliography)
## Technical Goals
*The technical goals are a list of objectives. They define what is expected to achieve in relation to the code, and renderer*
- Implement a functional 2D renderer using SSBOs, programmable vertex pulling, and bindless textures.
- Create a 2D platformer as a demonstration for the renderer.
- Ensure application is well commented and documented.
## Technical Risks 
*there are also risks which must not be overlooked. In order to take the risks into account they are written down in the TDD.*
- CPU vertex buffer and handle buffer could become full.
- Performance may be negatively impacted by lots of entities on the screen.
## Code Style Guidelines
*Being one of the most important of the TDD, in this section are described the code conventions that will be applied during the development of the whole project, in order to have an organized and homogeneous code. The thoroughness of the code style guidelines depends on the programmer and their objectives.*
### Naming Rules
*Explains in which language the code must be, how variables and functions must be named, the use of signs like parentheses and whitespaces or the need of using comments.*
- Code written in C++.
- All variable names written in English.
- Names must not be ambiguous.
#### Indentation
```cpp
if (conditional) {
    //!< Do Something
}
```
#### Iterator Variables
- For iterative loops containing a number, use ***i***. For nested loops, use ***j***, and ***k***.
```cpp
for (int i = 0; i < num; i++) {
    //!< Do Something
}
```
#### Static and Member Variables
- Static variables should be prefixed with ***_s***, and member variables should be prefixed with ***_m***.
```cpp
float m_variable;
static float s_variable;
```
#### Whitespace
- Use to improve readability. Add spaces betweem operators and operands, commas, and semicolons.
```cpp
a = (b + c) * d
```
``` cpp
while (true)
```
```cpp
aFunction(param1, param2, param3)
```
```cpp
for (int i = 0; i < num; i++)
```
#### Comments
*Comments should follow [Doxygen Commenting syntax](#bibliography) [1]*
- File names should be commented as such
```cpp
/** @file file.cpp */
```
- Same line comments look as followed
```cpp 
if (a = b) {
    c++ //!< Iterates c
}
```
- Comment blocks are done and annotated with
```cpp
/**
 * @brief
 * @details
 * @param
 */
```
### Variables
*Explains how to manage the variables, how to declare and initialize them and whether to declare them inside public, protected or private part when using classes or structs.*
- Will be defined as public when they are to be accessed by a class that the class it is apart of does not inherit from.
- Will be defined as private when they are to only be accessed inside its class.
- Will be defined as protected when they are to be accessed by members that the class inherits from.
### Conditionals
*Describes how to manage conditionals, whether to separate the if line from the functions inside the conditional or to put everything in the same line, when to use scopes {} or if it is preferred a conditional with operators or without them.*
Conditionals should be structured as:
```cpp
if (thing) {

}
```
Rather than:
``` cpp
if (thing == true)
```
### Classes and Structs 
*It is basically a convention of when to use classes and when structs and how to write the elements inside them.*
- Class names should always be capitalised.
- Use structs when class could be broken down to a data structure.
```cpp
Class Something {
public:
    Something()
    ~Something()
    void publicFunction()
    float publicVariable{ 0.f };
private:
    void privateFunction();
private:
    float privateVariable{ 0.f };
}
```
- Variables of classes and structs should be orgainised with alignment in mind.
## External Libraries 
This project uses the following external libraries:
- [glm](#bibliography) [2]
- [glfw](#bibliography) [3]
- [GLAD](#bibliography) [4]
- [tracy](#bibliography) [5]
- [ENTT](#bibliography) [6]
- [STB](#bibliography) [7]
- [ImGui](#bibliography) [8]
## How Data Flows
### CPU-Side
- Accumilate all data from scene
  - Vertex data 
  - Texture handle data
- Send data to GPU
- Issue instanced draw call
- If either SSBO is at capacity, issue instanced draw call
  
### GPU-Side 
- Vertex shader
  - Pulls through per vertex data using PVP per instance
- Fragment shader
  - Colours fragment
### Programmable Vertex Pulling and SSBOs
### Bindless Textures
## Code Orgainisation Overview (UML)
*The UML offers a general outlook of the structure the code will have and the inheritance relation between its classes. UML diagrams show the functions and the variables included in each module. It is a guide used to see the whole picture of the code. Nevertheless, this guide will change as the project goes by and the game evolves, becoming more complex each time and being extended with more specified UML diagrams of the emergent code modules.*

![Figure 1][UML.png]
## Bibliography
*Citations are done using the APA 7 style.*
- [1] Doxygen Manual: Documenting the code. (n.d.). Www.doxygen.nl. https://www.doxygen.nl/manual/docblocks.html
- [2] g-truc. (2025). GitHub - g-truc/glm: OpenGL Mathematics (GLM). GitHub.
https://github.com/g-truc/glm.git
- [3] glfw. (2024, February 23). GitHub - glfw/glfw: A multi-platform library for OpenGL, OpenGL ES, Vulkan, window and input. GitHub. https://github.com/glfw/glfw.git
- [4] SimonCouplandDMU. (2025, April 4). GitHub - SimonCouplandDMU/DMUGlad: Glad for use in DMU C++ modules. GitHub. https://github.com/SimonCouplandDMU/DMUGlad.git
- [5] wolfpld. (2025, December 11). GitHub - wolfpld/tracy: Frame profiler. GitHub. https://github.com/wolfpld/tracy.git
- [6] skypjack. (2025, November 20). GitHub - skypjack/entt: Gaming meets modern C++ - a fast and reliable entity component system (ECS) and much more. GitHub. https://github.com/skypjack/entt.git
- [7] nothings. (2025). GitHub - nothings/stb: stb single-file public domain libraries for C/C++. GitHub. https://github.com/nothings/stb.git
- [8] ocornut. (2019, December 6). ocornut/imgui. GitHub. https://github.com/ocornut/imgui

[UML.png]: UML.png