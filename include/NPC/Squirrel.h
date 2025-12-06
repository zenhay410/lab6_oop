#ifndef SQUIRREL_H
#define SQUIRREL_H

#include "NPC/NPC.h"

class Squirrel : public NPC {
public:
    Squirrel(const std::string& n, int x, int y)
        : NPC(n, x, y) {}

    std::string getType() const override { return "Squirrel"; }
    bool canAttack(const NPC* other) const override;
};

#endif
