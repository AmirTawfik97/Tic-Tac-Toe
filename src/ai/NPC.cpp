#include "NPC.h"

namespace AIPlayer
{
    NPC::NPC(std::unique_ptr<Client> client, const Difficulty& diff, const char& sym)
        : Actor("AI", sym), client{ std::make_unique<Client>(client) }, difficulty{ diff }
    {
    }

}