#include "Actor.h"

Actor::Actor(const std::string& name, const char& sym)
    : name{ name }, symbol{ sym }, score{ 0 }
{
}

void Actor::incrementScore()
{
    ++score;
}

std::string Actor::getName() const
{
    return name;
}

unsigned int Actor::getScore() const
{
    return score;
}

char Actor::getSymbol() const
{
  return symbol;
}

void Actor::toggleSymbol()
{
  if (this->symbol == 'X')
    this->symbol = 'O';
  else
    this->symbol = 'X';
}

void Actor::print(std::ostream& os) const
{
    os << "Player Name: " << name << "[" << symbol << "]" << "\n"
        << "Player Score: " << score;
}