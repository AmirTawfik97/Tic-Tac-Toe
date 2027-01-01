#pragma once

#include <optional>
#include <vector>

#include "Player.h"
#include "Map.h"
#include "NPC.h"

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
    public:
        /// @brief Mark the start of a new Game
        /// @return Selected game mode either PvE or PvP
        GameMode startNewGame();

        /// @brief Select how hard the AI model behaves
        /// @return the difficult of the AI
        AIPlayer::Difficulty setAIDifficulty() const;

        /// @brief Mark the start of a round
        /// @param currPlayer the player who will start
        void startRound(const Actor& currPlayer);

        /// @brief Get the round status based on the current map
        /// @param map the current map of the round
        /// @return the round status and the winning symbol
        std::pair<RoundStatus, std::optional<char>> getRoundStatus(const Map& map) const;

        /// @brief Mark the end of a round and who won
        /// @param winner winner player
        /// @return true if the round ended whether win/draw
        bool terminateRound(const std::optional<std::shared_ptr<Actor>> winner);

        /// @brief Mark the end of a full Game
        /// @param playerList list of players
        void terminateGame(const std::vector<std::shared_ptr<Actor>> playerList) const;

    private:
        int round{ 1 };
        GameMode mode{ GameMode::PvP };
    };
}

using RoundController = RoundManager::RoundController;
using RoundStatus = RoundManager::RoundStatus;
using GameMode = RoundManager::GameMode;
