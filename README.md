# 2D Renderer Final Year Project - DRAFT
## James Tebbutt (P2802744)
### Project Intentions
This project focuses on the design and development of a 2D rendering system, a core component in computer graphics used to display images, shapes, and animations on screen. It explores how graphical data is processed and transformed into visual output using rendering pipelines and efficient algorithms, including programmable vertex pulling for flexible data handling and bindless textures for scalable resource management. The work is situated within real-time graphics applications such as games and user interfaces. Key concepts such as coordinate systems, rasterisation, and drawing primitives are examined to establish a foundation for understanding modern 2D rendering systems.
### CMake Structure
<details>
<summary> Root </summary>

```cmake
# CMakeList.txt follows same structure as one provided in GAMR3531

cmake_minimum_required(VERSION 3.10...3.29)

project("Final Year Project" VERSION 1.0.0)

# Prevent windows.h min max macros upsetting std::min and std:max from algorithm.h
add_compile_definitions(NOMINMAX)

# Give access to the root CMakeLists.txt (this) file  and README in Solution explorer
add_custom_target(CMakeRoot SOURCES ${CMAKE_SOURCE_DIR}/CMakeLists.txt ${CMAKE_SOURCE_DIR}/README.md)

# Add renderer2D
add_subdirectory("renderer2D")

# Add prototype
add_subdirectory("prototype")

# Add finalProject
add_subdirectory("finalProject")

# Startup project
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT finalProject)
```

</details><br>

This creates the .sln and adds the subdirectories to the Visual Studio. 

<details>
<summary> renderer2D CMake </summary>

```Cmake
# CMakeList.txt follows same structure as one provided in GAMR3531

cmake_minimum_required(VERSION 3.10...3.29)

set(RENDERER_NAME "renderer2D")

# Library Files
set (RENDERER_HEADER_FILES
	"include/core/scene.hpp"
	"include/components/renderComponent.hpp"
	"include/components/transformComponent.hpp"
	"include/rendering/renderer.hpp"
	"include/windows/window.hpp"
	"include/renderer2D.hpp"
)

set (RENDERER_SOURCE_FILES
	"src/rendering/renderer.cpp"
	"src/windows/window.cpp"
)

# Add library target (renderer) and include directory
add_library(${RENDERER_NAME} ${RENDERER_SOURCE_FILES} ${RENDERER_HEADER_FILES})
target_include_directories(${RENDERER_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
# Visual Studio filters
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "src" FILES ${RENDERER_SOURCE_FILES})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/include" PREFIX "include" FILES ${RENDERER_HEADER_FILES})
```

</details><br>

Prototype and finalProject are structured identically and only declares "include" and "src" files. However, the CMake for the renderer2D also handles installing dependencies for the project. Examples are ENTT, and tracy. 

<details>
<summary> Adding dependencies </summary>

```cmake
# Add external libraries
include(FetchContent)

find_package(OpenGL REQUIRED)

set(GLM_ENABLE_CXX_20 ON CACHE BOOL "" FORCE)
set(GLM_BUILD_LIBRARY ON CACHE BOOL "" FORCE)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 		1.0.1
)

FetchContent_Declare(
	glfw 
	GIT_REPOSITORY	https://github.com/glfw/glfw.git 
	GIT_TAG			3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/SimonCouplandDMU/DMUGlad.git
  GIT_TAG        gl4.6_core_ARB_bindless_texure
 )

FetchContent_Declare(tracy
	GIT_REPOSITORY https://github.com/wolfpld/tracy.git 
	GIT_TAG v0.13.1
	GIT_SHALLOW TRUE
	GIT_PROGRESS TRUE
)

FetchContent_Declare(entt
	GIT_REPOSITORY https://github.com/skypjack/entt.git
	GIT_TAG	v3.13.2
)
```

</details><br>

ENTT is a 3rd party library for an entity component system that is used throughout development. Tracy is a profiling application that I plan to utilise to continually optimise this projetc.<br> 
### Creating a Window and Establishing GLFW Context
My window variable is a unique pointer to a GLFWwindow and GLFWWinDeleter, a lambda function that acts as the destructor for the window. 
```cpp
// Managed GLFW window handle. Uses custom deleter to call glfwDestroyWindow.
	std::unique_ptr<GLFWwindow, GLFWWinDeleter> m_window;
```
```cpp
/**
 * @brief Unique pointer deleter type for managing GLFWwindow lifetime.
 *
 * This type can be used with `std::unique_ptr<GLFWwindow, GLFWWinDeleter>`
 * to ensure `glfwDestroyWindow` is called when the wrapper is destroyed.
 */
using GLFWWinDeleter = decltype(
	[](GLFWwindow* window) {
		glfwDestroyWindow(window);
	});
```
The properties of the window, e.g. size and title, are stored in a struct called ```WindowProperties```. This is passed into one of the three main functions in the Window class, ```openWindow()```. The other two relevant functions are ```initWindow()``` and ```update()```. ```initWindow()``` is responsible for configuring and setting up GLFW version, hints, and initialising GLFW with ```glfwInit()```. The ```openWindow()``` creates a window and sets it to the current GLFW context using ```glfwMakeContextCurrent()```. While inside this function I also check that GLAD has been correctly initalised. Finally, ```update()``` polls events with ```glfwPollEvents()``` and swaps buffers with ```glfwSwapBuffers()```. This is done once per frame with deltaTime and a ```tick()``` function.<br>

<details>
<summary> WindowProperties</summary>

```cpp
 /**
  * @brief Configuration properties used when creating a window.
  *
  * Populate an instance of this struct and pass it to `Window::openWindow()`
  * to control title, size and fullscreen / resizability behavior.
  */
struct WindowProperties {
	// Window title string (null-terminated C string).
	const char* title{ "" };
	// Window size in pixels (width, height).
	glm::ivec2 size{ 800, 600 };
	// Whether the window can be resized by the user.
	bool isResizeable{ true };
	// Whether the window should be created fullscreen.
	bool isFullscreen{ false };

	WindowProperties() = default;

	/**
	 * @brief Construct a WindowProperties instance with explicit values.
	 * @param newTitle Null-terminated C string for the window title.
	 * @param s Initial window size as glm::ivec2(width, height).
	 * @param resizeable If true, the window will be resizable.
	 * @param fullscreen If true, the window will be created fullscreen.
	 */
	WindowProperties(const char* newTitle, glm::ivec2 s, bool resizeable, bool fullscreen) :
		title(newTitle),
		size(s),
		isResizeable(resizeable),
		isFullscreen(fullscreen)
	{}
};
```

</details>
<details>
<summary> initWindow() </summary>

```cpp
 /**
  * @brief Initialize the underlying window subsystem (GLFW).
  *
  * Configures GLFW and sets the OpenGL context hints used when creating
  * the window. This must be called before `openWindow()`.
  */
void Window::initWindow() {

	if (!glfwInit()) {
		throw std::runtime_error("Failed to initialise GLFW");
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}
```

</details>
<details>
<summary> openWindow() </summary>

```cpp
/**
 * @brief Create and open a GLFW window using the provided properties.
 *
 * Allocates the GLFW window and stores it in the managed unique_ptr with
 * a custom deleter. Sets the OpenGL context current on the created window,
 * registers the `Window` instance as the GLFW user pointer and installs a
 * close-callback which sets the internal close flag.
 *
 * @param properties WindowProperties describing title, size and mode.
 */
void Window::openWindow(WindowProperties& properties) {
	m_window = std::unique_ptr<GLFWwindow, GLFWWinDeleter>(glfwCreateWindow(properties.size.x, properties.size.y, properties.title, nullptr, nullptr));

	if (m_window == nullptr) {
		glfwTerminate();
		throw std::runtime_error("Failed to create window");
	}
	glfwMakeContextCurrent(m_window.get());

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		std::cout << "Failed to initialize GLAD" << std::endl;

	glfwSwapInterval(0);

	std::cout << "Version" << glGetString(GL_VERSION) << std::endl;

	glfwSetWindowUserPointer(m_window.get(), static_cast<void*>(this));

	glfwSetWindowCloseCallback(m_window.get(),
		[](GLFWwindow* window)
		{
			Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
			win->m_shouldClose = true;
		}
	);
}
```

</details>
<details>
<summary> update() </summary>

```cpp
/**
 * @brief Perform a single frame update for the window.
 *
 * Polls pending events, swaps the front and back buffers for the OpenGL
 * context and updates per-frame timing via `tick()`.
 */
void Window::onUpdate() {
	float timestep = m_deltaTime;
	glfwPollEvents();
	glfwSwapBuffers(m_window.get());
	tick();
}
```

</details>
<details>
<summary> tick() </summary>

```cpp
/**
 * @brief Update internal timing values for the current frame.
 *
 * Reads the global GLFW time and computes `m_deltaTime` as the difference
 * from the previous frame time. Updates `m_lastFrame` for the next tick.
 */
void Window::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}
```

</details><br>

An addition function that is important for stopping the window from closing immediately upon open is an inline function called ```shouldClose()``` which return the boolean m_shouldClose.
```cpp
	/**
	 * @brief Query whether the window has requested to close.
	 * @return True if the window should close, false otherwise.
	 */
	inline bool shouldClose() { return m_shouldClose; }
``` 
<br> Application.cpp and application.hpp are responsible for initialising and running the program. The ```init()``` function defines the parameters for the window, initialises and opens it, and marks the application as running. To expand further, it does this using the ```WindowProperties``` struct we declared in Window.hpp and a instanced variable of Window ```m_window;```. Using this variable, we can call the functions inside the window class that are needed to initialise and open the application. 

<details>
<summary> init() </summary>

```cpp
 /**
  * @brief Initialize the demo application.
  *
  * Configures window properties (title, size, resizability), initializes
  * the platform window subsystem and opens the application window.
  * After successful initialization, sets the internal running flag so
  * the main loop in `run()` will execute.
  */
void Application::init() {
	// Configure window properties
	WindowProperties winProp;
	winProp.title = "Demo Project";
	winProp.size = glm::ivec2(1024, 800);
	winProp.isResizeable = false;

	// Initialize window subsystem and open the window with configured properties
	m_window.initWindow();
	m_window.openWindow(winProp);
	// Mark the application as running
	m_isRunning = true;
}
```

</details><br>

The next function in application.cpp is ```run()``` which contains a while loop that keeps the render window open for as long as ```m_isRunning``` is true. Inside of this loop is ```m_window.update()```. For more details on what the function does, go to the section where I discuss setting up the render window.

<details>
<summary> run() </summary>

```cpp
/**
 * @brief Run the application's main loop.
 *
 * Repeatedly polls window events and updates the window until a close
 * request is detected. When `m_window.shouldClose()` returns true, the
 * loop exits and the application will stop running.
 */
void Application::run() {
	while (m_isRunning) {
		// Exit when the window requests close
		m_isRunning = !m_window.shouldClose();
		// Perform per-frame update (event polling, swap buffers, etc.)
		m_window.onUpdate();
	}
	glfwTerminate();
}
```

</details>

<br>Finally, main.cpp acts as an entry point and simply initialises and runs the project using an instance of demo to call the required functions.
```cpp
#pragma once
#include "application.hpp"

/**
 * @file main.cpp
 * @brief Program entry point for the application.
 *
 * Creates a `Application` instance, initializes subsystems and
 * enters the application's main loop.
 */

 /**
  * @brief Application entry point.
  *
  * Constructs the `Application` object, calls `init()` to prepare required
  * resources (window, renderer, etc.) and then calls `run()` to execute
  * the main loop until the application exits.
  *
  * @return Exit code (0 indicates successful execution).
  */
int main() {

	Application app;
	app.init();
	app.run();

	return 0;
}
```
### Drawing Quads
***TLDR - When referencting programmable vertex pulling in this documentation, It will be abreviated to pvp for consiseness. This is not to be confused with player versus player.*** <br>
For the sake of testing and furthering my understanding, I drew quads with a VBO, pvp, and a combination of pvp and bindless textures. The renderer will use the latter of the three as it still maintains the same functionality as the other two on top of rendering textures.<br>

#### Textured Quads with SSBOs and PVP
To begin, I define the quad vertices in the header for use later when I pack the data into an SSBO.
```cpp
glm::vec2 m_quadVertices[4] {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)	//!< Top-right
	};
```
Next, I define a struct for the vertices and create a vector of struct that I'll populate with the vertex data to be read by the shader.
```cpp
struct Vertex {
	glm::vec4 colour; //!< RGBA colour of the vertex
	glm::vec2 position; //!< Position of the vertex in 2D space
	glm::vec2 uv; //!< Texture coordinates for the vertex
	// uint64_t padding; //!< Padding to ensure the struct is 32 bytes in size for std430 layout in shaders
};
```
```cpp
std::vector<Vertex> m_cpuVertBuffer; //!< Stores vertex data passed in from SSBO
```
The setup for the texture handle SSBO is the same as for the vertex data with the exception being, I'm not defining a struct but instead just creating a vector of uint64s that will be read by the fragment shader as Sampler2Ds. 
```cpp
std::vector<uint64_t> m_textureHandles; //!< Stores texture handles for bindless textures
```
With the setup done, I construct the quad in the Renderer class constructor. This includes:
- Looping through each vertex and populating each vertex with their associated colour, position, and UV. 
- Create the VAO and VBO for the quad.
- Bind VBO to an SSBO at location 0. 
- Create the texture and get its handle.
- Make the texture handle the resident texture handle.
- Push the handle back into the handle vector and construct VBO and SSBO at location 1.

<details>
<summary> Renderer CTor </summary>

```cpp
	glViewport(0, 0, 1024, 800); //!< Set viewport to match window dimensions
	
	/************************************
	 * Vertex data SSBO setup
	 ***********************************/

	glm::vec2 uvs[] = {
		glm::vec2(-0.25f, -0.3f),	//!< Bottom-left
		glm::vec2(0.25f, -0.3f),	//!< Bottom-right
		glm::vec2(-0.25f, 0.3f),	//!< Top-left
		glm::vec2(0.25f, 0.3f)		//!< Top-right
	};

	/** Push vertices to CPU-side vertex buffer to be accessed by SSBO */
	for (int i = 0; i < 4; i++) { //!< Only working with quads so4 vertices
		m_cpuVertBuffer.push_back({
			.colour = m_defaultColour,
			.position = m_quadVertices[i],
			.uv = uvs[i],
		});
	}

	GLuint quadVao; //!< Create VAO
	glCreateVertexArrays(1, &quadVao);
	glBindVertexArray(quadVao);

	GLuint dataVertices; //!< Create VBO for vertices
	glCreateBuffers(1, &dataVertices);
	glNamedBufferStorage(dataVertices, sizeof(Vertex) * m_cpuVertBuffer.size(), (const void*)m_cpuVertBuffer.data(), GL_DYNAMIC_STORAGE_BIT);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dataVertices); //!< Bind VBO to SSBO binding point 0 for shader access

	/************************************
	 * Texture handle SSBO setup
	 ***********************************/

	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	/** Setting texture parameters */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width = 512;
	int height = 512;
	int channels = 4;

	/** Load data of texture */
	unsigned char* data = stbi_load("./assets/textures/missing_texture.png", &width, &height, &channels, 4);
	if (data) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		throw std::runtime_error("Failed to load texture");
	}
	stbi_image_free(data);

	GLuint64 handle = 0;
	handle = glGetTextureHandleARB(texture); //!< Get texture handle for bindless textures (not used in shader yet)
	glMakeTextureHandleResidentARB(handle); //!< Make texture handle resident for shader access (not used in shader yet)
	m_textureHandles.push_back(handle); //!< Store texture handle for later use (not used in shader yet)

	GLuint dataHandles;
	glCreateBuffers(1, &dataHandles);
	glNamedBufferStorage(dataHandles, sizeof(uint64_t) * m_textureHandles.size(), (const void*)m_textureHandles.data(), 0);

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, dataHandles);

	// glClearColor(0.f, 0.f, 0.1f, 1.f); //!< Set clear color to a dark blue shade
	glClear(GL_COLOR_BUFFER_BIT); //!< Clear the screen to prepare for rendering

	drawTexturedQuad(); //!< Draw a textured quad using the vertex data stored in the GPU-side SSBO, with texture coordinates and texture handle
```

</details>


---
### TO-DO List
- [x] Write up project intentions.
- [x] Write up CMake Documentation.
- [x] Document Window Generation and GL context code.
- [x] Document main loop implementation.
- [] Document textured quad with SSBOs and pvp.
- [] Document scene creation and structure.
- [] Document Renderer class.
---