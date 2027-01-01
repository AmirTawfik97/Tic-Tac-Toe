#include <format>

#include "NPC.h"


namespace AIPlayer
{
    NPC::NPC(const Difficulty& diff, const char& sym)
        : Actor("AI", sym), client{ llmclient::ClientConfig() }, difficulty{ diff }
    {
    }

    int NPC::makeMove(const Map& map) const
    {
        std::string prompt = std::format("Take this Tic-Tac-Toe Map:\n {}\nTry to add {} to an empty cell", map.getMap(), symbol);
        std::string stringDiff{};
        switch (difficulty)
        {
        case Difficulty::EASY:
            stringDiff = "you don't block the opponent path";
            break;
        case Difficulty::MEDIUM:
            stringDiff = "you make random moves that migh hinder the opponent path";
            break;
        case Difficulty::HARD:
            stringDiff = "you act like a real player preventing your opponent of winning nad try to win";
            break;
        default:
            break;
        }
        std::string instruction = std::format("The opponent chose difficulty {} which means {}, your output should be a single number between 1 and 9 inclusive in an unoccupied cell, cells count from the most top left cell with 1 and end with 9 at the right bottom cell, definition of winner is when a certain symbol completes a full row, column or a diagonal. example of complete rows ([1,2,3], [4,5,6], [7,8,9]), columns ([1,4,7], [2,5,8], [3,6,9]) and diagonals ([1,5,9], [3,5,7])",
            static_cast<int>(difficulty), stringDiff);
        std::string out = client.ask(prompt, instruction, 10);
        return std::stoi(out);
    }

    int NPC::retryMove(const Map& map, const int& prevPosition) const
    {
        std::string prompt = std::format("Your input: {} to this Tic-Tac-Toe Map:\n {}\nTry again with a valid input for a an empty cell that has neither 'X' or 'O'", prevPosition, map.getMap());
        std::string stringDiff{};
        switch (difficulty)
        {
        case Difficulty::EASY:
            stringDiff = "you don't block the opponent path";
            break;
        case Difficulty::MEDIUM:
            stringDiff = "you make random moves that migh hinder the opponent path";
            break;
        case Difficulty::HARD:
            stringDiff = "you act like a real player preventing your opponent of winning nad try to win";
            break;
        default:
            break;
        }
        std::string instruction = std::format("The opponent chose difficulty {} which means {}, your output should be a single number between 1 and 9 inclusive in an unoccupied cell, cells count from the most top left cell with 1 and end with 9 at the right bottom cell, definition of winner is when a certain symbol completes a full row, column or a diagonal. example of complete rows ([1,2,3], [4,5,6], [7,8,9]), columns ([1,4,7], [2,5,8], [3,6,9]) and diagonals ([1,5,9], [3,5,7])",
            static_cast<int>(difficulty), stringDiff);
        return std::stoi(client.ask(prompt, instruction, 10));
    }

}