#pragma once
#include <QGraphicsEllipseItem>

class Collectible:public QGraphicsEllipseItem {
 private:
     int row, col;
     int points;
 public:
     int getRow() const;
     int getCol() const;
     int getPoints() const;
     Collectible(int row, int col, int points, int size, int offset);
     virtual bool isSpecial() const;
 };
