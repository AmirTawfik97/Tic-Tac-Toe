#pragma once

#include "I_Printable.h"

#include <iostream>

class Player : public I_Printable
{

private:
  std::string name;
  unsigned int score;
  char symbol;
  static unsigned int p_count;

public:
  explicit Player();
  explicit Player(std::string name, char sym);

  explicit Player(const Player& player);
  explicit Player(Player&& player) = default;

  Player& operator=(const Player& player) = default;
  Player& operator=(Player&& player) = default;

  bool operator==(const Player& player) const;

  virtual void print(std::ostream& os) const override;

  /// @brief get a Player name
  /// @return player name string
  std::string getName() const;

  /// @brief get a player score
  /// @return player score
  unsigned int getScore() const;
  
  /// @brief increment a player score
  void incrementScore();

  /// @brief get a player symbol
  /// @return the player symbol char
  char getSymbol() const;
  
  /// @brief switched a player current sybol to another symbol
  void toggleSymbol();

  virtual ~Player();
};
