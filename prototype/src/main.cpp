#pragma once
#include "prototype.hpp"

/**
 * @file main.cpp
 * @brief Program entry point for the Demo application.
 *
 * Creates a `Demo` instance, initializes application subsystems and
 * enters the application's main loop.
 */

 /**
  * @brief Application entry point.
  *
  * Constructs the `Demo` object, calls `init()` to prepare required
  * resources (window, renderer, etc.) and then calls `run()` to execute
  * the main loop until the application exits.
  *
  * @return Exit code (0 indicates successful execution).
  */
int main() {

	Prototype prototype;
	prototype.init();
	prototype.run();

	return 0;
}