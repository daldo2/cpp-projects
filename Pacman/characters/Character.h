#pragma once
#include <QGraphicsRectItem>
#include "Maze.h"

class Character : public QGraphicsRectItem {
protected:
    int row, col;
    int dRow = 0, dCol = 0;
public:
    Character(int row, int col);
    int getRow() const;
    int getCol() const;
    void step(const Maze& maze);
    void setDirection(int newDRow, int newDCol);
    bool canGo(int dRow, int dCol, const Maze& maze) const;
    void moveTo(int newRow, int newCol);
};
