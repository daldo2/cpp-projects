#include "Enemies.h"
#include <vector>

RandomEnemy::RandomEnemy(int row, int col) : Enemy(row, col, Qt::red) {
}

void RandomEnemy::chooseDirection(const Maze& maze, const Player& player) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    std::vector<std::pair<int, int>> options;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (canGo(newDRow, newDCol, maze) && !isBack) {
            options.push_back({newDRow, newDCol});
        }
    }
    pickRandom(options);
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
    std::vector<std::pair<int, int>> options;
    for (int i = 0; i < 4; i++) {
        int newDRow = directions[i][0];
        int newDCol = directions[i][1];
        bool isBack = (newDRow == -dRow && newDCol == -dCol);
        if (canGo(newDRow, newDCol, maze) && !isBack && isInArea(row + newDRow, col + newDCol)) {
            options.push_back({newDRow, newDCol});
        }
    }
    pickRandom(options);
}

RunnerEnemy::RunnerEnemy(int row, int col) : Enemy(row, col, QColor("orange")) {
    setDirection(-1, 0);
}

void RunnerEnemy::chooseDirection(const Maze& maze, const Player& player) {
    if (canGo(dRow, dCol, maze)) {
        return;
    }
    int directions[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int current = 0;
    for (int i = 0; i < 4; i++) {
        if (directions[i][0] == dRow && directions[i][1] == dCol) {
            current = i;
        }
    }
    int right = (current + 1) % 4;
    int left = (current + 3) % 4;
    std::vector<std::pair<int, int>> options;
    if (canGo(directions[right][0], directions[right][1], maze)) {
        options.push_back({directions[right][0], directions[right][1]});
    }
    if (canGo(directions[left][0], directions[left][1], maze)) {
        options.push_back({directions[left][0], directions[left][1]});
    }
    pickRandom(options);
}
