#include "GameEngine.h"


int main()
{
	/*
	 * Start A new Game
	 * Instantiate a new GameEngine
	 */

	GameEngine::getInstance();

	char terminate{ '_' };
	std::cout << "Thank You for Playing !\nPress any key to terminate...";
	std::cin >> terminate;

	return 0;
}