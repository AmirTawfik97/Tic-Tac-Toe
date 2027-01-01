#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "Map.h"
#include "Actor.h"
#include "RoundController.h"
#include "Client.h"

enum class ErrorType
{
  NoErr = 0,
  out_of_bound,
  invalid,
  MAX = invalid
};

class GameEngine
{
  // Singleton Class
  GameEngine();

public:
  static GameEngine& getInstance();
  virtual ~GameEngine();
  GameEngine(const GameEngine& GEngine) = delete;
  GameEngine& operator=(const GameEngine& GEngine) = delete;

  /* Game Engine Functions */
private:
  
  Client& createClient() const;

/// @brief Run Game loop
  void run();

  /// @brief Shows player Score
  void showPlayerScores() const;

  /// @brief Checks if the current player made a correct input
  /// @param pos current player entered position
  /// @return if the input is valid, out of bound, ocuupied or invalid
  ErrorType playerInput(int pos) const;

  /// @brief Update the winner player based on the complete symbol
  /// @param symbol the symbol that completes a full (Row/Column/Diagonal)
  /// @return the winner player
  Actor& checkWinner(const char& symbol);

  /// @brief checks if maximum score is reached
  /// @return if the maximum score is reached
  bool maxScoreReached() const;

  /// @brief switch current player after a valid input
  void switchCurrentPlayer();

  /// @brief updates the map with a valid player's input
  /// @param curr current player
  /// @param pos valid input position
  void setMap(const Actor& curr, const int pos);

  /// @brief print the current map
  void printMap() const;

private:
  Map map;
  std::vector<std::unique_ptr<Actor>> playerList{2};
  Actor* currPlayer;
  std::optional<Actor*> winner;
  bool isRoundTerminated{ false };
  unsigned int maxScore = 0;
  std::unique_ptr<RoundController> _roundController;
};
