#pragma once

#include <string>
#include "Map.h"

#include "IPrintable.h"

class Actor : public IPrintable
{
public:
    explicit Actor(const std::string& name, const char& sym);

    virtual void print(std::ostream& os) const override;
    
    /// @brief get Actor name
    /// @return Actor name
    virtual std::string getName() const;

    /// @brief get a Actor score
    /// @return Actor score
    virtual unsigned int getScore() const;

    /// @brief increment a Actor score
    virtual void incrementScore();

    /// @brief get a Actor symbol
    /// @return the Actor symbol char
    virtual char getSymbol() const;

    /// @brief switched a Actor current sybol to another symbol
    virtual void toggleSymbol();

    /// @brief make the actor make a move, Actor = user input, NPC = prompt
    /// @param map the current make
    /// @return if the input is acceptable
    virtual int makeMove(const Map& map) const = 0;

protected:
    std::string name;
    unsigned int score;
    char symbol;
};