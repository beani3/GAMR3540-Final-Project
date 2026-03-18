#pragma once  
#include "renderer2D.hpp"

/**
 * @file demo.hpp
 * @brief Demo application entry wrapper.
 *
 * Contains the `Demo` class which is responsible for initializing
 * application subsystems (window, renderer, etc.) and driving the
 * main loop.
 */

 /**
  * @brief Simple demo application class.
  *
  * The `Demo` class owns the platform/window wrapper and exposes
  * simple lifecycle methods to initialize resources and run the
  * application's main loop.
  */
class Prototype {
public:
	/**
	 * @brief Initialize the application.
	 *
	 * This should set up the window, renderer and any other resources
	 * required before entering the main loop. It is safe to call
	 * repeatedly as long as resources are guarded appropriately.
	 */
	void init();

	/**
	 * @brief Run the application's main loop.
	 *
	 * This will poll events, update state and render frames until the
	 * window indicates it should close. Control returns when the loop exits.
	 */
	void run();
private:
	/**
	 * @brief Indicates whether the main loop is currently running.
	 *
	 * Set to `true` while `run()` is executing; used to control loop exit
	 * and orderly shutdown of resources.
	 */
	bool m_isRunning{ false };
	/**
	 * @brief Platform/window abstraction.
	 *
	 * Provides window creation, event polling, frame timing and close
	 * state. See `Window` for available operations such as `initWindow()`,
	 * `openWindow()`, `onUpdate()` and `shouldClose()`.
	 */
	Window m_window;
};