#include "RoundController.h"

namespace GameController
{
    void RoundController::startNewGame()
    {
int gameMode = 0;
    std::cout << "\t\t\tT I C -- T A C -- T O E -- G A M E\t\t\t" << std::endl;
    std::cout << "\t\t\t**********************************" << std::endl;
    std::cout << "Main Menu:" << std::endl;

    std::cout << "1 - Human vs Human" << std::endl;
    std::cout << "2 - Human vs AI" << std::endl;

    while (gameMode != 1 || gameMode!= 2)
    {
        gameMode = readInt();
    }
    }

    void RoundController::startRound()
    {
        std::cout << "Round " << round << ":" << std::endl;
    std::cout << currPlayer->getName() << " starts" << std::endl;
    std::cout << "***********************************" << std::endl;
    printMap();
    std::cout << "***********************************" << std::endl;
    }

    void RoundController::terminateGame()
    {
        if (playerList[0].getScore() > playerList[1].getScore())
    {
        std::cout << "!!!" << playerList[0].getName() << " is WINNER !!!" << std::endl;
    }
    else
        std::cout << "!!! " << playerList[1].getName() << " is WINNER !!!" << std::endl;
}
    }

    RoundStatus RoundController::terminateRound()
    {
        if (winner != NULL)
    {
        winner->incrementScore();
        std::cout << winner->getName() << " Won this round!" << std::endl;
    }
    else
    {
        std::cout << "This Round is a draw!" << std::endl;
    }

    ++round;

    playerList[0].toggleSymbol();
    playerList[1].toggleSymbol();

    if (playerList[0].getSymbol() == 'X')
        currPlayer = playerList;
    else
        currPlayer = playerList + 1;

    map.resetMap();
    }

}