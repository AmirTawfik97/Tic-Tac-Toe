#include "Player.h"

Player::Player(const std::string& name, const char& sym)
  : Actor(name, sym)
{
}

bool Player::makeMove(const Map& map) const
{
   return true;
}