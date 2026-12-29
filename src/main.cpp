#include <iostream>
#include <conio.h>

#include "GameEngine.h"

void waitForKey()
{
    std::cout << "Press any key to exit..." << std::flush;
    _getch();
}

int main()
{
	/*
	 * Start A new Game
	 * Instantiate a new GameEngine
	 */

	GameEngine::getInstance();

	std::cout << "Thank You for Playing !\n";
    waitForKey();

	return 0;
}