/** filename windowImplementtion.cpp */
#pragma once
#include "windows/windowImplementation.hpp"
#include <iostream>

void WindowImplementation::initWindow() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, m_isResizeable);
}

void WindowImplementation::openWindow(WindowProperties& properties) {
	m_window = std::unique_ptr<GLFWwindow, GLFWWinDeleter>(glfwCreateWindow(properties.width, properties.height, properties.title, nullptr, nullptr));

	if (m_window == nullptr) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(m_window.get());
}

void WindowImplementation::onUpdate(float timestep) {
	/** Checks at start of each loop if the program has been
	 * instructed to close, if not then swap buffers and poll for events
	 */
	while (!glfwWindowShouldClose(m_window.get())) {
		glfwSwapBuffers(m_window.get());
		glfwPollEvents();
	}
}

void WindowImplementation::processInput() {

}