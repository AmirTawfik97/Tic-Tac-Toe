#pragma once

#include "IPrintable.h"

#include <iostream>

class Map : public IPrintable
  {

    
    public:
    Map();
    
    std::string getMap() const;
    
    /// @brief update map with current player valid input
    /// @param pos position of the input
    /// @param sym symbol of the input
    void updateMap(const int pos, const char sym);
    
    /// @brief cleans the map of all symbols
    void resetMap();
    
    /// @brief get a requested position/cell in map
    /// @param pos position to be fetched
    /// @return the character of the position (Empty/Occupied)
    char getPos(int pos) const;
    
    /// @brief chech if a comple row is complete of a corresponding symbol
    /// @param sym the symbol to be checked for complete rows 
    /// @return true if the row is complete
    bool checkRowsComplete(char sym) const;
    
    /// @brief chech if a comple column is complete of a corresponding symbol
    /// @param sym the symbol to be checked for complete columns
    /// @return true if the column is complete
    bool checkColumnComplete(char sym) const;
    
    /// @brief chech if a comple diagonal is complete of a corresponding symbol
    /// @param sym the symbol to be checked for complete diagonals 
    /// @return true if the row is complete
    bool checkDiagonalComplete(char sym) const;
    
    /// @brief check if map cells are empty
    /// @return true if none is occupied, false if all are occupied
    bool checkEmptyCell() const;

    void print(std::ostream& os) const override;
    
    virtual ~Map();
    
    private:
      char s_map[3][3];
  };
