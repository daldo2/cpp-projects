
#include "Character.h"
#include <QPen>

Character::Character(int row, int col): row(row), col(col){
    setRect(0, 0, Maze::TILE, Maze::TILE);
    setPos(col * Maze::TILE, row * Maze::TILE);
    setPen(Qt::NoPen);
}

int Character::getRow() const{
    return row;
}
int Character::getCol() const{
    return col;
}

void Character::step(const Maze &maze) {
    int newRow = row + dRow;
    int newCol = col + dCol;
    if (!maze.isWall(newRow,newCol)) {
        row = newRow;
        col = newCol;
        setPos(col * Maze::TILE, row * Maze::TILE);
    }
}
bool Character::canGo(int dRow, int dCol, const Maze& maze) const {
    return !maze.isWall(row + dRow,col + dCol);
}

void Character::moveTo(int newRow, int newCol) {
    row = newRow;
    col = newCol;
    setPos(col * Maze::TILE, row * Maze::TILE);
}

void Character::setDirection(int newDRow, int newDCol) {
    dRow = newDRow;
    dCol = newDCol;
}
