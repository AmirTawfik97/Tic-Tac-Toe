#include <format>
#include <string>

#include "NPC.h"


namespace AIPlayer
{
    NPC::NPC(const Difficulty& diff, const char& sym)
        : Actor("AI", sym), client{ llmclient::ClientConfig() }, difficulty{ diff }
    {
    }

    int NPC::makeMove(const Map& map) const
    {
        auto cellState = [&map](int i, int j) -> std::string {
            char cell = map.getMap().at(i).at(j);
            return cell == ' ' ? "EMPTY" : std::string(1, cell);
            };

        auto unrollMap = [&map, cellState]() -> std::string {
            std::string roll{ "" };
            for (int i = 0; i < 3; ++i)
                for (int j = 0;j < 3; ++j)
                    roll.append(std::format("{} = {}\n", (3 * i) + j + 1, cellState(i, j)));

            return roll;
            };

        std::string prompt = std::format(
            "Tic-Tac-Toe current board:\n"
            "{}\n"
            "AI symbol: {}\n"
            "Opponent symbol: {}\n"
            "Select one empty cell for the AI.",
            unrollMap(),
            symbol,
            symbol == 'X' ? 'O' : 'X'
        );

        std::string stringDiff{};

        switch (difficulty)
        {
        case Difficulty::EASY:
            stringDiff =
                "Choose any available cell. Do not attempt to win, "
                "block the opponent, or follow a particular strategy. "
                "Avoid consistently preferring the center.";
            break;

        case Difficulty::MEDIUM:
            stringDiff =
                "Take an immediate winning move if available. "
                "Otherwise, prefer corners and edges. "
                "Do not deliberately block the opponent.";
            break;

        case Difficulty::HARD:
            stringDiff =
                "Priority 1: Win immediately if possible. "
                "Priority 2: Block an immediate opponent win. "
                "Priority 3: Create opportunities for future wins. "
                "Priority 4: Prevent the opponent from creating winning opportunities.";
            break;

        default:
            throw std::invalid_argument("Invalid AI difficulty");
        }

        std::string instruction = std::format(
            "You are a Tic-Tac-Toe AI playing against a human.\n"
            "\n"
            "RULES:\n"
            "- The board has 9 cells numbered 1 to 9.\n"
            "- Numbering starts at the top-left and ends at the bottom-right.\n"
            "- Select only an empty cell.\n"
            "- Three matching symbols in a row, column, or diagonal win.\n"
            "\n"
            "DIFFICULTY: {}\n"
            "{}\n"
            "\n"
            "STRICT OUTPUT FORMAT:\n"
            "- Return exactly one digit from 1 to 9.\n"
            "- Return the number of the selected empty cell.\n"
            "- Do not include explanations, reasoning, punctuation, or markdown.\n"
            "- Do not repeat or paraphrase the input.\n"
            "- Your entire response must be a single digit.",
            static_cast<int>(difficulty),
            stringDiff
        );
        std::string out = client.ask(prompt, instruction, 36);
        return std::stoi(out);
    }

    int NPC::retryMove(const Map& map, const int& prevPosition) const
    {
        /// TODO: Improve AI retries if first try fails 
        return 0;
    }

}