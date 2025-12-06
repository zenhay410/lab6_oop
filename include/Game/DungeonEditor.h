#ifndef DUNGEONEDITOR_H
#define DUNGEONEDITOR_H

#include <vector>
#include <memory>
#include "Factory/NPCFactory.h"
#include "Game/BattleVisitor.h"
#include "Observers/FightObserver.h"

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    BattleVisitor battleVisitor;
    std::shared_ptr<ConsoleObserver> consoleObserver;
    std::shared_ptr<FileObserver> fileObserver;

public:
    DungeonEditor();

    bool addNPC(const std::string& type, const std::string& name, int x, int y);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void printAllNPCs() const;
    void startBattle(double range);
    void printMap(int size) const;

    size_t getNPCCount() const { return npcs.size(); }
};

#endif
