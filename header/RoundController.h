#pragma once

#include "Player.h"
#include "Map.h"
#include <optional>

namespace RoundManager
{
    enum class GameMode
    {
        PvP = 1,
        PvE = 2,
        MAX = PvE
    };

    enum class RoundStatus
    {
        Win,
        Draw,
        Pass,
        MAX = Pass
    };

    class RoundController
    {
    private:
        int round{1};
        GameMode mode{ GameMode::PvP };


    public:
        GameMode startNewGame();
        void startRound(const Player& currPlayer);
        std::pair<RoundStatus, std::optional<char>> getRoundStatus(const Map& map) const;
        bool terminateRound(const std::optional<Player> winner);
        void terminateGame(const Player* playerList) const;
    };
}

using RoundController = RoundManager::RoundController;
using RoundStatus = RoundManager::RoundStatus;
using GameMode = RoundManager::GameMode;
