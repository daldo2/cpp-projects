#pragma once
#include <string>
#include <vector>

class Maze {
private:
    std::vector<std::string> tiles;
public:
    static const int TILE = 50;
    Maze();
    int getRows() const;
    int getCols() const;
    bool isWall(int row, int col) const;
    char getTile(int row, int col) const;
};