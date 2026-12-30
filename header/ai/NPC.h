#pragma once

// #include "Client.h"
// #include "Player.h"
// #include "Map.h"

// // Non-Playable Character
// namespace AIPlayer
// {
//     enum class Difficulty
//     {
//         EASY = 1,
//         MEDIUM = 2,
//         HARD = 3,
//         MAX = HARD
//     };

//     class NPC : public Player
//     {
//     private:
//         Client client;
//         Difficulty difficulty;

//     public:
//         explicit NPC(const Player& ai, const Client& client, const Difficulty& diff);

//         bool makeMove(const Map& map);
//         bool retryMove(const Map& map);
//     };
// } // namespace AIPlayer 