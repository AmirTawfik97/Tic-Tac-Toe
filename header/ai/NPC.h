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
        explicit NPC(std::unique_ptr<Client> client, const Difficulty& diff, const char& sym);

        int makeMove(const Map& map) const override;
        bool retryMove(const Map& map) const;

    private:
        std::unique_ptr<Client> client = std::make_unique<Client>(llmclient::ClientConfig{});
        Difficulty difficulty;
    };
} // namespace AIPlayer 

using NPC = AIPlayer::NPC;