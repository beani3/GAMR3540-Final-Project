#include "core/application.hpp"
#include <core/input.hpp>
#include <iostream>

/**
 * @file application.cpp
 * @brief Implementation of the application lifecycle.
 *
 * Sets up window properties, initializes the window subsystem, and
 * runs the main loop until the window requests closure.
 */

 /**
  * @brief Initialize the application.
  *
  * Configures window properties (title, size, resizability), initializes
  * the platform window subsystem and opens the application window.
  * After successful initialization, sets the internal running flag so
  * the main loop in `run()` will execute.
  */
void Application::init() {
	// Configure window properties
	WindowProperties winProp;
	winProp.title = "Renderer Demonstration : The Game";
	winProp.size = glm::ivec2(1024, 800);
	winProp.isResizeable = false;

	// Initialize window subsystem and open the window with configured properties
	m_window.initWindow();
	m_window.openWindow(winProp);
	InputSystem::get().m_rawWinPtr = &m_window;
	m_finalProject = new FinalProject();
	// Mark the application as running
	m_isRunning = true;
}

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

		m_finalProject->onRender();
		m_finalProject->onUpdate();
		m_window.onUpdate();
		onKeyPressed();
	}
	glfwTerminate();
}

void Application::onKeyPressed() {
	if (InputSystem::get().isKeyPressed(GLFW_KEY_ESCAPE)) {
		std::cout << "Exiting program" << std::endl;
		m_isRunning = false;
	}
}
