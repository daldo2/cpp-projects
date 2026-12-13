//
// Created by arch_dave on 12/12/26.
//

#include "SpecialCollectible.h"
#include "Maze.h"

SpecialCollectible::SpecialCollectible(int row,int col) : Collectible(row, col, 50, Maze::TILE * 0.80,Maze::TILE * 0.10) {
}

bool SpecialCollectible::isSpecial() const {
    return true;
}
