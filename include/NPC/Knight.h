#ifndef KNIGHT_H
#define KNIGHT_H

#include "NPC/NPC.h"

class Knight : public NPC {
public:
    Knight(const std::string& n, int x, int y)
        : NPC(n, x, y) {}

    std::string getType() const override { return "Knight"; }
    bool canAttack(const NPC* other) const override;
};

#endif
