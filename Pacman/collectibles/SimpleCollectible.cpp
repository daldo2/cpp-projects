
#include "SimpleCollectible.h"
#include "Maze.h"

SimpleCollectible::SimpleCollectible(int row,int col) : Collectible(row, col, 25, Maze::TILE * 0.2,Maze::TILE * 0.4) {

}
