
#include "Player.h"
#include <QBrush>

Player::Player(int row, int col): Character(row, col) {
    setBrush(Qt::green);
};

void Player::turn(const Maze &maze) {
    if (canGo(newDRow, newDCol, maze)) {
        dRow = newDRow;
        dCol = newDCol;
    }
}

void Player::setNextDirection(int intRow, int intCol) {
    newDCol = intCol;
    newDRow= intRow;
}
