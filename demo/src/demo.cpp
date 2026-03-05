/** filename demo.cpp */
#include "demo.hpp"

void Demo::init() {
	WindowProperties winProp;
	winProp.title = "Demo Project";
	winProp.size = glm::ivec2(1024, 800);
	winProp.isResizeable = false;

	m_window.initWindow();
	m_window.openWindow(winProp);
	m_isRunning = true;
}

void Demo::run() {
	while (m_isRunning) {
		m_isRunning = !m_window.shouldClose();
		m_window.onUpdate();
	}
}

void Demo::close() {

}