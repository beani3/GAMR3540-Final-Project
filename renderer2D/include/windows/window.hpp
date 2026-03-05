/** filename window.hpp */
#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include <glm/glm.hpp>

/**
 * @brief Window properties struct and default values for window creation
 */
struct WindowProperties {
	const char* title{ "" };
	glm::ivec2 size{ 800, 600 };
	bool isResizeable{ true };
	bool isFullscreen{ false };

	WindowProperties() = default;

	WindowProperties(const char* newTitle, glm::ivec2 s, bool resizeable, bool fullscreen) :
		title(newTitle),
		size(s),
		isResizeable(resizeable),
		isFullscreen(fullscreen)
	{}
};

/** Destroy render window with a lamda function */
using GLFWWinDeleter = decltype(
	[](GLFWwindow* window) {
		glfwDestroyWindow(window);
	}
	);

class Window {
public:
	Window() = default;
	void initWindow();
	void openWindow(WindowProperties& properties);
	void onUpdate();
	inline bool shouldClose() { return m_shouldClose; }
private:
	std::unique_ptr<GLFWwindow, GLFWWinDeleter> m_window;
	//time stuff
	float m_currentFrame = 0.0;
	float m_deltaTime = 0.0;
	float m_lastFrame = 0.0;

	void tick(); // delta time
	bool m_shouldClose{ false };
};