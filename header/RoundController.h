#pragma once

namespace GameManager
{
    enum class GameMode
    {
        PvE = 1,
        PvP = 2,
        MAX = PvP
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
        GameMode mode{ GameMode::PvP };


    public:
        void startNewGame();
        void startRound();
        RoundStatus terminateRound();
        void terminateGame();
    };
}

using RoundController = GameManager::RoundController;
using RoundStatus = GameManager::RoundStatus;
using GameMode = GameManager::GameMode;
