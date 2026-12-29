#include "RoundController.h"

#include <iostream>
#include "HelperMethods.h"
#include <format>

namespace RoundManager
{
    GameMode RoundController::startNewGame()
    {
        std::cout << "\t\t\tT I C -- T A C -- T O E -- G A M E\t\t\t\n";
        std::cout << "\t\t\t**********************************\n";
        // Game Mode Selection
        std::cout << "Main Menu:\n";
        std::cout << "1 - Human vs Human\n";
        std::cout << "2 - Human vs AI (Requires Ollama)\n";

        int gameMode{ 0 };
        while (gameMode != 1 || gameMode != 2)
        {
            std::cout << "Enter Game Mode: ";
            gameMode = readInt();
            if (gameMode < 1 && gameMode > 2)
                std::cout << "\nEnter a valid Game Mode(1 or 2)!";
            else
            {
                break;
            }
        }
        return GameMode(gameMode);
    }

    void RoundController::startRound(const Player& currPlayer)
    {
        std::cout << std::format("Round {}:\n", round);
        std::cout << std::format("{} starts\n", currPlayer.getName());
    }

    std::pair<RoundStatus, std::optional<char>> RoundController::getRoundStatus(const Map& map) const
    {
        if (map.checkColumnComplete('O') || map.checkRowsComplete('O') || map.checkDiagonalComplete('O'))
            return { RoundStatus::Win,'O' };
        else if (map.checkColumnComplete('X') || map.checkRowsComplete('X') || map.checkDiagonalComplete('X'))
            return { RoundStatus::Win,'X' };
        else if (!map.checkEmptyCell())
            return { RoundStatus::Draw, std::nullopt };
        else
            return { RoundStatus::Pass, std::nullopt };

    }


    bool RoundController::terminateRound(const std::optional<Player> winner)
    {
        if (winner)
        {
            std::cout << std::format("{} Won this round!\n", winner.value().getName());
        }
        else
        {
            std::cout << "This Round is a draw!\n";
        }
        ++round;
        return true;
    }

    void RoundController::terminateGame(const Player* playerList) const
    {
        if (playerList[0].getScore() > playerList[1].getScore())
        {
            std::cout << "!!!" << playerList[0].getName() << " is WINNER !!!" << std::endl;
        }
        else
            std::cout << "!!! " << playerList[1].getName() << " is WINNER !!!" << std::endl;
    }

}