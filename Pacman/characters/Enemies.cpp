#include "Enemies.h"
#include <cstdlib>
#include <vector>

RandomEnemy::RandomEnemy(int row, int col) : Enemy(row, col, Qt::red) {
}

void RandomEnemy::chooseDirection(const Maze& maze, const Player& player) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    std::vector<int> options;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (canGo(newDRow, newDCol, maze) && !isBack) {
            options.push_back(i);
        }
    }
    if (options.empty()) {
        setDirection(-dRow, -dCol);
        return;
    }
    int chosen = options[std::rand() % options.size()];
    setDirection(directions[chosen][0], directions[chosen][1]);
}

ChaserEnemy::ChaserEnemy(int row, int col) : Enemy(row, col, Qt::magenta) {
}

void ChaserEnemy::chooseDirection(const Maze& maze, const Player& player) {
    goTowards(maze, player.getRow(), player.getCol());
}

GuardEnemy::GuardEnemy(int row, int col, int minRow, int maxRow, int minCol, int maxCol)
    : Enemy(row, col, Qt::cyan), minRow(minRow), maxRow(maxRow), minCol(minCol), maxCol(maxCol) {
}

bool GuardEnemy::isInArea(int row, int col) const {
    return row >= minRow && row <= maxRow && col >= minCol && col <= maxCol;
}

void GuardEnemy::chooseDirection(const Maze& maze, const Player& player) {
    if (isInArea(player.getRow(), player.getCol())) {
        goTowards(maze, player.getRow(), player.getCol());
        return;
    }
    if (!isInArea(row, col)) {
        goTowards(maze, (minRow + maxRow) / 2, (minCol + maxCol) / 2);
        return;
    }
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    std::vector<int> options;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (canGo(newDRow, newDCol, maze) && !isBack && isInArea(row + newDRow, col + newDCol)) {
            options.push_back(i);
        }
    }
    if (options.empty()) {
        setDirection(-dRow, -dCol);
        return;
    }
    int chosen = options[std::rand() % options.size()];
    setDirection(directions[chosen][0], directions[chosen][1]);
}

RunnerEnemy::RunnerEnemy(int row, int col) : Enemy(row, col, QColor("orange")) {
    setDirection(-1, 0);
}

void RunnerEnemy::chooseDirection(const Maze& maze, const Player& player) {
    if (canGo(dRow, dCol, maze)) {
        return;
    }
    int sides[2][2] = {{dCol, -dRow}, {-dCol, dRow}};
    std::vector<int> options;
    for (int i = 0; i < 2; i++) {
        if (canGo(sides[i][0], sides[i][1], maze)) {
            options.push_back(i);
        }
    }
    if (options.empty()) {
        setDirection(-dRow, -dCol);
        return;
    }
    int chosen = options[std::rand() % options.size()];
    setDirection(sides[chosen][0], sides[chosen][1]);
}
