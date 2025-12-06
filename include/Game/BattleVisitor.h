#ifndef BATTLEVISITOR_H
#define BATTLEVISITOR_H

#include <vector>
#include <memory>
#include <cmath>
#include "NPC/NPC.h"
#include "Observers/FightObserver.h"

class BattleVisitor {
private:
    std::vector<std::shared_ptr<FightObserver>> observers;
    double battleRange = 30.0;

public:
    void addObserver(std::shared_ptr<FightObserver> obs) { observers.push_back(obs); }
    void setBattleRange(double r) { battleRange = r; }

    void battle(std::vector<std::shared_ptr<NPC>>& npcs);
};

#endif
