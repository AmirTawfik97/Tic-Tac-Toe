#include <format>
#include <cstdlib> 
#include <ctime>

#include "GameEngine.h"
#include "HelperMethods.h"
#include "Player.h"
#include "NPC.h"

GameEngine::GameEngine()
    : winner{ std::nullopt }, _roundController{ std::make_unique<RoundController>() }
{
    std::string player1Name = "Player 1";
    std::string player2Name = "Player 2";
    srand(time(0));
    int randVal = 0;
    randVal = (rand() % (2 - 1 + 1)) + 1; // Magic Number
    auto symbol = [randVal](int inc) -> char { return (randVal + inc) % 2 == 0 ? 'X' : 'O'; }; // symbol randomizer
    if (_roundController->startNewGame() == GameMode::PvE)
    {
        std::cout << "***********************************\n";
        AIPlayer::Difficulty diff = _roundController->setAIDifficulty();
        std::cout << "***********************************\n";
        std::cout << "Enter Player 1 Name: ";
        std::getline(std::cin, player1Name);
        // Client client = Client(llmclient::ClientConfig());
        playerList.at(0) = std::make_shared<Player>(player1Name, symbol(0));
        playerList.at(1) = std::make_shared<NPC>(diff, symbol(1));
    }
    else
    {
        std::cout << "Enter Player 1 Name: ";
        std::getline(std::cin, player1Name);
        std::cout << "Enter Player 2 Name: ";
        std::getline(std::cin, player2Name);
        playerList.at(0) = std::make_unique<Player>(player1Name, symbol(0));
        playerList.at(1) = std::make_unique<Player>(player2Name, symbol(1));
    }

    std::cout << "***********************************\n";

    // Keep Looping till a correct value is enterred
    for (;;)
    {
        std::cout << "Set Maximum Score (1-10): ";
        const int value = readInt();
        if (value >= 1 && value <= 10)
        {
            maxScore = value;
            break;
        }
        std::cerr << "Invalid max score. Enter a score between 1 and 10.\n";
    }

    std::cout << "***********************************\n";

    std::cout << *playerList.at(0) << "\n"
        << "------------------\n"
        << *playerList.at(1) << std::endl;
    std::cout << "***********************************" << std::endl;
    std::cout << "     |     |     \n"
        << "  " << "1" << "  |  " << "2" << "  |  " << "3" << " \n"
        << "_____|_____|_____\n"
        << "     |     |     \n"
        << "  " << "4" << "  |  " << "5" << "  |  " << "6" << " \n"
        << "_____|_____|_____\n"
        << "     |     |     \n"
        << "  " << "7" << "  |  " << "8" << "  |  " << "9" << " \n"
        << "     |     |     " << std::endl;

    std::cout << "***********************************\n";
    if (playerList.at(0)->getSymbol() == 'X')
        currPlayer = playerList.at(0);
    else
        currPlayer = playerList.at(1);

    map = Map();

    run();
}

void GameEngine::run()
{
    /* Game Super Loop */
    for (;;)
    {
        _roundController->startRound(*currPlayer);
        std::cout << "***********************************\n";
        printMap();
        std::cout << "***********************************\n";
        /* Round Super Loop */
        while (!isRoundTerminated)
        {
            int pos;
            ErrorType inputStatus;
            // Validate User Input
            do
            {
                std::cout << std::format("{}[{}]'s input: ", currPlayer->getName(), currPlayer->getSymbol());
                pos = currPlayer->makeMove(map);
                std::cout << std::format("{}\n", pos);
                inputStatus = playerInput(pos);
                switch (inputStatus)
                {
                case ErrorType::NO_ERR:
                    setMap(*currPlayer, pos);
                    break;
                case ErrorType::INVALID:
                    std::cout << std::format("{} tried {}\n", currPlayer->getName(), pos);
                    std::cout << "This position is already occupied\n";
                    break;
                case ErrorType::OUT_OF_BOUND:
                    std::cout << "Input is outside\n";
                    break;
                }
            } while (inputStatus != ErrorType::NO_ERR);

            std::cout << "***********************************\n";
            printMap();
            std::cout << "***********************************\n";

            switchCurrentPlayer();

            auto [roundStatus, sym] = _roundController->getRoundStatus(map);

            // Actively check the round status
            switch (roundStatus)
            {
            case RoundStatus::Win:
                checkWinner(sym.value())->incrementScore();
                winner = checkWinner(sym.value());
                isRoundTerminated = _roundController->terminateRound(winner);
                break;
            case RoundStatus::Draw:
                winner.reset();
                isRoundTerminated = _roundController->terminateRound(winner);
                break;
            case RoundStatus::Pass:
            default:
                break;
            }

            if (isRoundTerminated)
            {
                std::cout << "***********************************\n";
                break;
            }
        }

        isRoundTerminated = false;
        map.resetMap();
        playerList.at(0)->toggleSymbol();
        playerList.at(1)->toggleSymbol();
        currPlayer = playerList.at(0)->getSymbol() == 'X' ? playerList.at(0) : playerList.at(1);

        showPlayerScores();

        std::cout << "***********************************\n";
        if (maxScoreReached())
        {
            _roundController->terminateGame(playerList);
            break;
        }
    }
}

void GameEngine::printMap() const
{
    std::cout << map << std::endl;
}

void GameEngine::showPlayerScores() const
{
    std::cout << *playerList.at(0) << std::endl;
    std::cout << "***********************************\n";
    std::cout << *playerList.at(1) << std::endl;
}

ErrorType GameEngine::playerInput(int pos) const
{
    if (pos >= 1 && pos <= 9)
    {
        if (map.getPos(pos) == ' ')
            return ErrorType::NO_ERR;
        else
            return ErrorType::INVALID;
    }
    else
        return ErrorType::OUT_OF_BOUND;
}

std::shared_ptr<Actor> GameEngine::checkWinner(const char& symbol)
{
    return playerList.at(0)->getSymbol() == symbol ? playerList.at(0) : playerList.at(1);
}

bool GameEngine::maxScoreReached() const
{
    if (playerList.at(0)->getScore() >= maxScore ||
        playerList.at(1)->getScore() >= maxScore)
        return true;
    else
        return false;
}

void GameEngine::switchCurrentPlayer()
{
    if (currPlayer == playerList.at(0))
        currPlayer = playerList.at(1);
    else
        currPlayer = playerList.at(0);
}

void GameEngine::setMap(const Actor& curr, const int pos)
{
    map.updateMap(pos, curr.getSymbol());
}

GameEngine& GameEngine::getInstance()
{
    static std::unique_ptr<GameEngine> instance(new GameEngine());
    return *instance;
}

GameEngine::~GameEngine() {}