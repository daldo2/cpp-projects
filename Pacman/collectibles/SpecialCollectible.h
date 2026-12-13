#pragma once
#include "Collectible.h"

class SpecialCollectible: public Collectible {
    public:
    SpecialCollectible(int row, int col);
    bool isSpecial() const override;
};