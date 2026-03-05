/** filename main.cpp */
#pragma once
#include "demo.hpp"

/** @brief entry point  of Demo
 * @details initialize window and start main 
 * loop. @return 0 on success
 */
int main() {

	Demo test;
	test.init();
	test.run();
	test.close();

	return 0;
}