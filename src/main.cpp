#include "GameEngine.h"
#include "HelperMethods.h"
#include <format>
#include <memory>

int main()
{
	/*
	 * Start A new Game
	 * Instantiate a new GameEngine
	 */

	std::unique_ptr<RoundController> controller =  std::make_unique<RoundController>();
	GameEngine* game = GameEngine::getInstance();

	int pos = 0;
	ErrorType inputStatus;


	char terminate{ '_' };
	std::cout << "Thank You for Playing !\nPress any key to terminate...";
	std::cin >> terminate;

	return 0;
}