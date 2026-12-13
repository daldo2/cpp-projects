
#include "Collectible.h"
#include "Maze.h"
#include <QBrush>

Collectible::Collectible(int row, int col, int points, int size, int offset): row(row),col(col),points(points){
    setRect(offset, offset, size, size);
    setPos(col * Maze::TILE, row * Maze::TILE);
    setBrush(Qt::yellow);
}

int Collectible::getRow() const {
    return row;
}

int Collectible::getCol() const {
    return col;
}

int Collectible::getPoints() const {
    return points;
}

bool Collectible::isSpecial() const {
    return false;
}


