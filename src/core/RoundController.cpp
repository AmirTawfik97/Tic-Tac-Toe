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

        while (true)
        {
            std::cout << "Enter Game Mode: ";
            const int gameMode = readInt();

            if (gameMode == 1 || gameMode == 2)
                return static_cast<GameMode>(gameMode);

            std::cout << "Enter a valid Game Mode (1 or 2)!\n";
        }
    }

    AIPlayer::Difficulty RoundController::setAIDifficulty() const
    {
        // AI difficulty selection
        std::cout << "Enter AI Diffiulty: \n";
        std::cout << "1 - Easy - I Will let you Win\n";
        std::cout << "2 - Medium - I Might let you Win\n";
        std::cout << "3 - Hard - Try to Win\n";

        while (true)
        {
            std::cout << "Enter Difficulty: ";
            const int diff = readInt();

            if (diff == 1 || diff == 2 || diff == 3)
                return static_cast<AIPlayer::Difficulty>(diff);

            std::cout << "Enter a valid Difficulty (1 or 2 or 3)!\n";
        }
    }

    void RoundController::startRound(const Actor& currPlayer)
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


    bool RoundController::terminateRound(const std::optional<std::shared_ptr<Actor>> winner)
    {
        if (winner)
        {
            std::cout << std::format("{} Won this round!\n", winner.value()->getName());
        }
        else
        {
            std::cout << "This Round is a draw!\n";
        }
        ++round;
        return true;
    }

    void RoundController::terminateGame(const std::vector<std::shared_ptr<Actor>> playerList) const
    {
        if (playerList.at(0)->getScore() > playerList.at(1)->getScore())
        {
            std::cout << std::format("!!!{} is WINNER !!!\n", playerList.at(0)->getName());
        }
        else
            std::cout << std::format("!!!{} is WINNER !!!\n", playerList.at(1)->getName());
    }

}