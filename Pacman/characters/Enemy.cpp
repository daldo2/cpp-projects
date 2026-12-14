#include "Enemy.h"
#include <QBrush>
#include <cstdlib>

Enemy::Enemy(int row, int col, QColor color) : Character(row, col), normalColor(color), startRow(row), startCol(col) {
    setBrush(normalColor);
}

void Enemy::goTowards(const Maze& maze, int targetRow, int targetCol) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int bestDistance = -1;
    int bestDRow = -dRow;
    int bestDCol = -dCol;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (!canGo(newDRow, newDCol, maze) || isBack) {
            continue;
        }
        int distance = std::abs(row + newDRow - targetRow) + std::abs(col + newDCol - targetCol);
        if (bestDistance == -1 || distance < bestDistance) {
            bestDistance = distance;
            bestDRow = newDRow;
            bestDCol = newDCol;
        }
    }
    setDirection(bestDRow, bestDCol);
}

void Enemy::fleeDirection(const Maze& maze, const Player& player) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int bestDistance = -1;
    int bestDRow = -dRow;
    int bestDCol = -dCol;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (!canGo(newDRow, newDCol, maze) || isBack) {
            continue;
        }
        int distance = std::abs(row + newDRow - player.getRow()) + std::abs(col + newDCol - player.getCol());
        if (distance > bestDistance) {
            bestDistance = distance;
            bestDRow = newDRow;
            bestDCol = newDCol;
        }
    }
    setDirection(bestDRow, bestDCol);
}

void Enemy::move(const Maze& maze, const Player& player) {
    tickCounter++;
    int stepEvery = STEP_EVERY;
    if (frightened) {
        stepEvery = FRIGHTENED_STEP_EVERY;
    }
    if (tickCounter < stepEvery) {
        return;
    }
    tickCounter = 0;
    if (frightened) {
        fleeDirection(maze, player);
    }
    else {
        chooseDirection(maze,player);
    }
    step(maze);
}

void Enemy::setFrightened(bool value) {
    frightened = value;
    if (frightened) {
        setBrush(Qt::blue);
    }
    else {
        setBrush(normalColor);
    }
}

bool Enemy::isFrightened() const {
    return frightened;
}

void Enemy::respawn() {
    moveTo(startRow, startCol);
    setFrightened(false);
    setDirection(-1, 0);
    tickCounter = 0;
}

void Enemy::pickRandom(const std::vector<std::pair<int, int>>& options) {
    if (options.empty()) {
        setDirection(-dRow, -dCol);
        return;
    }
    std::pair<int, int> chosen = options[std::rand() % options.size()];
    setDirection(chosen.first, chosen.second);
}
