#pragma once

#include "Client.h"
#include "Actor.h"
#include "Map.h"

// Non-Playable Character
namespace AIPlayer
{
    enum class Difficulty
    {
        EASY = 1,
        MEDIUM = 2,
        HARD = 3,
        MAX = HARD
    };

    class NPC : public Actor
    {
    public:
        explicit NPC();
        explicit NPC(const Difficulty& diff, const char& sym);

        int makeMove(const Map& map) const override;
        int retryMove(const Map& map, const int& prevPosition) const;

    private:
        mutable Client client;
        Difficulty difficulty;
    };
} // namespace AIPlayer 

using NPC = AIPlayer::NPC;