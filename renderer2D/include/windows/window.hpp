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

template<typename Native, typename nativeDestructor>
class Window {
public:
	Window() = default;
	virtual ~Window() {};
protected:
	bool m_isResizeable = WindowProperties().isResizeable;
	bool m_isFullscreen = WindowProperties().isFullscreen;
	std::unique_ptr<Native, nativeDestructor> m_window;
private:
	virtual void initWindow() = 0;
	virtual void openWindow(WindowProperties& properties) = 0;
	virtual void onUpdate(float timestep) = 0;
	virtual void processInput() = 0;
};