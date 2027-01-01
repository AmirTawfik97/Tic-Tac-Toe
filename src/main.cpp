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
	try{
		GameEngine::getInstance();
	}
	catch(const std::exception& e)
	{
		std::cerr<<"\nERROR: " << e.what() << "\n";
		return 1;
	}
	std::cout << "Thank You for Playing !\n";
    waitForKey();

	return 0;
}