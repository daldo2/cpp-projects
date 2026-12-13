#pragma once
#include "Enemy.h"

class RandomEnemy : public Enemy {
public:
    RandomEnemy(int row, int col);
    void chooseDirection(const Maze& maze, const Player& player) override;
};

class ChaserEnemy : public Enemy {
public:
    ChaserEnemy(int row, int col);
    void chooseDirection(const Maze& maze, const Player& player) override;
};

class GuardEnemy : public Enemy {
private:
    int minRow, maxRow, minCol, maxCol;
    bool isInArea(int row, int col) const;
public:
    GuardEnemy(int row, int col, int minRow, int maxRow, int minCol, int maxCol);
    void chooseDirection(const Maze& maze, const Player& player) override;
};

class RunnerEnemy : public Enemy {
public:
    RunnerEnemy(int row, int col);
    void chooseDirection(const Maze& maze, const Player& player) override;
};
