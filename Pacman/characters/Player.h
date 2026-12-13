#pragma once
#include "Character.h"

class Player : public Character {
private:
       int newDRow = 0, newDCol= 0;
public:
       Player(int row, int col);
       void turn(const Maze& maze);
       void setNextDirection(int intRow, int intCol);

};