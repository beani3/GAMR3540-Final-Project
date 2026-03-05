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
	m_window = std::unique_ptr<GLFWwindow, GLFWWinDeleter>(glfwCreateWindow(properties.size.x, properties.size.y, properties.title, nullptr, nullptr));

	if (m_window == nullptr) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(m_window.get());

	glfwSetWindowUserPointer(m_window.get(), static_cast<void*>(this));

	glfwSetWindowCloseCallback(m_window.get(),
		[](GLFWwindow* window)
		{
			Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
			win->m_shouldClose = true;
		}
	);
}

void Window::onUpdate() {
	float timestep = m_deltaTime;
	glfwPollEvents();
	glfwSwapBuffers(m_window.get());
	tick();
}

// calculate delta time
void Window::tick() {
	m_currentFrame = glfwGetTime();
	m_deltaTime = m_currentFrame - m_lastFrame;
	m_lastFrame = m_currentFrame;
}
