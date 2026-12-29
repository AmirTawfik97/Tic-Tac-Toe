#pragma once

#include <memory>
#include <optional>

#include "Map.h"
#include "Player.h"
#include "RoundController.h"

enum class ErrorType
{
  NoErr = 0,
  out_of_bound,
  invalid,
  MAX = invalid
};

class GameEngine
{

private:
  Map map;
  Player playerList[2];
  Player currPlayer;
  std::optional<Player> winner;
  bool isRoundTerminated{ false };
  unsigned int maxScore = 0;
  std::unique_ptr<RoundController> _roundController;

  // Singleton Class
  static GameEngine* gameEngine_Ptr;
  GameEngine();


public:
  static GameEngine* getInstance();
  GameEngine(const GameEngine& GEngine) = delete;

  /* Game Engine Functions */
  void showPlayerScores() const;

  ErrorType playerInput(const Player& currPlayer, int pos) const;
  void checkWinner(const char& symbol);
  bool maxScoreReached() const;
  Player getCurrentPlayer() const;
  void switchCurrentPlayer();
  std::optional<Player> getWinner() const;
  void setMap(const Player& curr, const int pos);

private:
  void printMap() const;


  virtual ~GameEngine();
};
