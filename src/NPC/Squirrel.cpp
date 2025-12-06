#include "NPC/Squirrel.h"

bool Squirrel::canAttack(const NPC* other) const {
    return other && other->getType() == "Pegasus";
}
