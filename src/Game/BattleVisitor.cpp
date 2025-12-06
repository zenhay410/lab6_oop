#include "Game/BattleVisitor.h"

void BattleVisitor::battle(std::vector<std::shared_ptr<NPC>>& npcs)
{
    if (npcs.size() < 2) return;

    std::vector<bool> dead(npcs.size(), false);

    for (size_t i = 0; i < npcs.size(); ++i) {
        if (dead[i]) continue;

        for (size_t j = i + 1; j < npcs.size(); ++j) {
            if (dead[j]) continue;

            NPC& a = *npcs[i];
            NPC& b = *npcs[j];

            double dist = a.distanceTo(b);
            if (dist > battleRange) continue;

            int before = 0;
            for (bool d : dead) if (!d) before++;

            if (a.canAttack(&b)) {
                dead[j] = true;
                int after = before - 1;

                for (auto& obs : observers)
                    obs->onFight(a.getName(), b.getName(),
                                 a.getType(), b.getType(),
                                 a.getX(), a.getY(),
                                 b.getX(), b.getY(),
                                 dist, battleRange, before, after);
            }
            else if (b.canAttack(&a)) {
                dead[i] = true;
                int after = before - 1;

                for (auto& obs : observers)
                    obs->onFight(b.getName(), a.getName(),
                                 b.getType(), a.getType(),
                                 b.getX(), b.getY(),
                                 a.getX(), a.getY(),
                                 dist, battleRange, before, after);
            }
        }
    }

    std::vector<std::shared_ptr<NPC>> survivors;
    for (size_t i = 0; i < npcs.size(); ++i)
        if (!dead[i]) survivors.push_back(npcs[i]);

    npcs = survivors;
}
