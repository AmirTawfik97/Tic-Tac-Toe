#pragma once

#include "IPrintable.h"
#include "Actor.h"

class Player : public Actor
{
public:
  explicit Player(const std::string& name, const char& sym);

  virtual bool makeMove(const Map& map) const override;

  virtual ~Player() = default;

};
