/** filename window.cpp */
#pragma once
#include "windows/window.hpp"
#include <iostream>

void Window::initWindow() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

void Window::openWindow(WindowProperties& properties) {
	m_window = std::unique_ptr<GLFWwindow, GLFWWinDeleter>(glfwCreateWindow(properties.width, properties.height, properties.title, nullptr, nullptr));

	if (m_window == nullptr) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(m_window.get());
}

void Window::onUpdate(float timestep) {
	glfwPollEvents();
	glfwSwapBuffers(m_window.get());
}

void Window::processInput() {

}