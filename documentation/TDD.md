#### De Montfort Univerity - P2802744
# 2D Renderer with Demonstration TDD
## Technical Goals
- Implement a functional 2D renderer using SSBOs, programmable vertex pulling, and bindless textures.
- Create a 2D platformer as a demonstration for the renderer.
- Ensure application is well commented and documented.
## Technical Risks 
- CPU vertex buffer and handle buffer could become full.
- Performance may be negatively impacted by lots of entities on the screen.
## Code Style Guidelines
### Naming Rules
- Code written in C++.
- Variables and functions names will be with lowercase followed by uppercase. E.g. myFunction(), or myVariable.
- Variables that are members of a class are suffixed with m_, example being
- Variables that are static are suffixed with “s_”
### Variables
- Will be defined as public when they are to be accessed by a class that the class it is apart of does not inherit from.
- Will be defined as private when they are to only be accessed inside its class.
- Will be defined as protected when they are to be accessed by members that the class inherits from.
### Conditionals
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
- 
## External Libraries 
### OpenGL
### GLAD
### Tracy
### ENTT 
### STB
### ImGUI
## How Data Flows
### Programmable Vertex Pulling and SSBOs
### Bindless Textures
## Code Orgainisation Overview (UTM)
### Renderer Constructor
### Renderer Destructor
### Begin()
### End()
### Flush()
### Render()
## Bibliography
