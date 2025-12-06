#include "NPC/Knight.h"

bool Knight::canAttack(const NPC* other) const {
    return other && other->getType() == "Squirrel";
}
