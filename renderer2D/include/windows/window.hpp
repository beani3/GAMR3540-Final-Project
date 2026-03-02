/** filename window.hpp */
#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>

/**
 * @brief Window properties struct and default values for window creation
 */
struct WindowProperties {
	const char* title{ "" };
	uint32_t width{ 800 };
	uint32_t height{ 600 };
	bool isResizeable{ true };
	bool isFullscreen{ false };

	WindowProperties() = default;

	WindowProperties(const char* newTitle, uint32_t w, uint32_t h, bool resizeable, bool fullscreen) :
		title(newTitle),
		width(w),
		height(h),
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
	virtual ~Window() {};
protected:
	std::unique_ptr<GLFWwindow, GLFWWinDeleter> m_window;
private:
	void initWindow();
	void openWindow(WindowProperties& properties);
	void onUpdate(float timestep);
	void processInput();
};