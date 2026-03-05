/** filename demo.hpp */
#pragma once  
#include "renderer2D.hpp"

class Demo {
public:
	void init();
	void run();
	void close();
private:
	bool m_isRunning{ false };
	Window m_window;
};