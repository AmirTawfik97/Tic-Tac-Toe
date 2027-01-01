#include "Player.h"
#include "HelperMethods.h"

Player::Player(const std::string& name, const char& sym)
  : Actor(name, sym)
{
}

int Player::makeMove(const Map& map) const
{
   return readInt();
}