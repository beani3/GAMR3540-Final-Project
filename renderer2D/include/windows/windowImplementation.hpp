/** filename windowImplementation.hpp */
#pragma once
#include "windows/window.hpp"

/** Destroy render window with a lamda function */
using GLFWWinDeleter = decltype(
	[](GLFWwindow* window) {
		glfwDestroyWindow(window);
	}
);

class WindowImplementation : public Window<GLFWwindow, decltype(&glfwDestroyWindow)> {
public:
	WindowImplementation() = default;
	virtual void initWindow() override;
	virtual void openWindow(WindowProperties& properties) override;
	virtual void onUpdate(float timestep) override;
	virtual void processInput() override;
};