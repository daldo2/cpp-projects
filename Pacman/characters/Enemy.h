#pragma once
#include <QColor>
#include <utility>
#include <vector>
#include "Character.h"
#include "Player.h"

class Enemy : public Character {
protected:
    bool frightened = false;
    int tickCounter = 0;
    static const int STEP_EVERY = 2;
    QColor normalColor;
    int startRow, startCol;
    static const int FRIGHTENED_STEP_EVERY = 3;
    void goTowards(const Maze& maze, int targetRow, int targetCol);
    void pickRandom(const std::vector<std::pair<int, int>>& options);
public:
    Enemy(int row, int col, QColor color);

    virtual void chooseDirection(const Maze& maze, const Player& player) = 0;

    void fleeDirection(const Maze& maze, const Player& player);

    void move(const Maze& maze, const Player& player);

    void setFrightened(bool value);
    bool isFrightened() const;
    void respawn();
};
