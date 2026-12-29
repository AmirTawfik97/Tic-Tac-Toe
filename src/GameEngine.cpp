#include "GameEngine.h"
#include "HelperMethods.h"
#include <format>

GameEngine* GameEngine::gameEngine_Ptr = nullptr;

GameEngine::GameEngine()
    : winner{ std::nullopt }, _roundController{ std::make_unique<RoundController>() }
{
    std::string player1Name = "Player 1";
    std::string player2Name = "Player 2";
    srand(time(0));
    int randVal = 0;
    randVal = (rand() % (2 - 1 + 1)) + 1; // Magic Number
    if (_roundController->startNewGame() == GameMode::PvE)
    {
        std::cout << "Enter Player 1 Name: ";
        std::getline(std::cin, player1Name);
        player2Name = "AI";
    }
    else
    {
        std::cout << "Enter Player 1 Name: ";
        std::getline(std::cin, player1Name);
        std::cout << "Enter Player 2 Name: ";
        std::getline(std::cin, player2Name);
    }

    switch (randVal)
    {
    case 1:
        playerList[0] = Player(player1Name, 'X');
        playerList[1] = Player(player2Name, 'O');
        break;
    case 2:
        playerList[0] = Player(player1Name, 'O');
        playerList[1] = Player(player2Name, 'X');
        break;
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

    std::cout << playerList[0] << "\n"
        << "------------------\n"
        << playerList[1] << std::endl;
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
    if (playerList[0].getSymbol() == 'X')
        currPlayer = playerList[0];
    else
        currPlayer = playerList[1];

    map = Map();

    /* Game Super Loop */
    for (;;)
    {
        _roundController->startRound(currPlayer);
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
                std::cout << std::format("{}'s input: ", currPlayer.getName());
                pos = readInt();
                inputStatus = playerInput(currPlayer, pos);
                switch (inputStatus)
                {
                case ErrorType::NoErr:
                    setMap(currPlayer, pos);
                    break;
                case ErrorType::invalid:
                    std::cout << "This position is already occupied\n";
                    break;
                case ErrorType::out_of_bound:
                    std::cout << "Input is outside\n";
                    break;
                }
            } while (inputStatus != ErrorType::NoErr);

            std::cout << "***********************************\n";
            printMap();
            std::cout << "***********************************\n";

            switchCurrentPlayer();

            auto [roundStatus, sym] = _roundController->getRoundStatus(map);

            // Actively check the round status
            switch (roundStatus)
            {
            case RoundStatus::Win:
                checkWinner(sym.value());
                winner.value().incrementScore();
                playerList[0].toggleSymbol();
                playerList[1].toggleSymbol();
                if (playerList[0].getSymbol() == 'X')
                    currPlayer = playerList[0];
                else
                    currPlayer = playerList[1];
                map.resetMap();
                isRoundTerminated = _roundController->terminateRound(winner);
                break;
            case RoundStatus::Draw:
                winner = std::nullopt;
                map.resetMap();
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
    std::cout << playerList[0] << std::endl;
    std::cout << "***********************************\n";
    std::cout << playerList[1] << std::endl;
}

ErrorType GameEngine::playerInput(const Player& currPlayer, int pos) const
{
    if (pos >= 1 && pos <= 9)
    {
        if (map.getPos(pos) == ' ')
            return ErrorType::NoErr;
        else
            return ErrorType::invalid;
    }
    else
        return ErrorType::out_of_bound;
}

void GameEngine::checkWinner(const char& symbol)
{
    if (symbol == 'O')
    {
        if (playerList[0].getSymbol() == 'O')
            winner = playerList[0];
        else
            winner = playerList[1];
    }
    else if (symbol == 'X')
    {
        if (playerList[0].getSymbol() == 'X')
            winner = playerList[0];
        else
            winner = playerList[1];
    }
}

bool GameEngine::maxScoreReached() const
{
    if (playerList[0].getScore() >= maxScore ||
        playerList[1].getScore() >= maxScore)
        return true;
    else
        return false;
}

Player GameEngine::getCurrentPlayer() const
{
    return this->currPlayer;
}

void GameEngine::switchCurrentPlayer()
{
    if (currPlayer == playerList[0])
        currPlayer = playerList[1];
    else
        currPlayer = playerList[0];
}

std::optional<Player> GameEngine::getWinner() const
{
    return this->winner;
}

void GameEngine::setMap(const Player& curr, const int pos)
{
    map.updateMap(pos, curr.getSymbol());
}

GameEngine* GameEngine::getInstance()
{
    if (gameEngine_Ptr == NULL)
    {
        gameEngine_Ptr = new GameEngine();
        return gameEngine_Ptr;
    }
    else
        return gameEngine_Ptr;
}

GameEngine::~GameEngine()
{
    delete gameEngine_Ptr;
    gameEngine_Ptr = NULL;
}