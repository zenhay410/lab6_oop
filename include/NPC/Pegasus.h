#ifndef PEGASUS_H
#define PEGASUS_H

#include "NPC/NPC.h"

class Pegasus : public NPC {
public:
    Pegasus(const std::string& n, int x, int y)
        : NPC(n, x, y) {}

    std::string getType() const override { return "Pegasus"; }
    bool canAttack(const NPC* other) const override;
};

#endif
