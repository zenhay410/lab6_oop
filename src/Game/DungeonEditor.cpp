#include "Game/DungeonEditor.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>

DungeonEditor::DungeonEditor() {
    consoleObserver = std::make_shared<ConsoleObserver>();
    fileObserver    = std::make_shared<FileObserver>();
    battleVisitor.addObserver(consoleObserver);
    battleVisitor.addObserver(fileObserver);
}

bool DungeonEditor::addNPC(const std::string& type,
                           const std::string& name,
                           int x, int y)
{
    if (x < 0 || x > 1000 || y < 0 || y > 1000)
        return false;

    if (type == "Squirrel" && y > 500)
        return false;

    auto it = std::find_if(npcs.begin(), npcs.end(),
        [&](const auto& npc){ return npc->getName() == name; });

    if (it != npcs.end())
        return false;

    auto npc = NPCFactory::createNPC(type, name, x, y);
    if (!npc)
        return false;

    npcs.push_back(npc);
    return true;
}

bool DungeonEditor::saveToFile(const std::string& filename) const {
    std::ofstream f(filename);
    if (!f) return false;

    for (auto& npc : npcs)
        f << NPCFactory::saveToString(*npc) << "\n";

    return true;
}

bool DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream f(filename);
    if (!f) return false;

    npcs.clear();
    std::string line;

    while (std::getline(f, line)) {
        auto npc = NPCFactory::loadFromString(line);
        if (npc) npcs.push_back(npc);
    }

    return true;
}

void DungeonEditor::printAllNPCs() const {
    for (auto& npc : npcs)
        std::cout << npc->getType() << " " << npc->getName()
                  << " at (" << npc->getX() << "," << npc->getY() << ")\n";
}

void DungeonEditor::startBattle(double range) {
    battleVisitor.setBattleRange(range);
    battleVisitor.battle(npcs);
}

void DungeonEditor::printMap(int size) const {
    if (size < 2) size = 2;

    std::vector<std::vector<char>> grid(size, std::vector<char>(size, '.'));

    if (!npcs.empty()) {
        int maxX = 0;
        int maxY = 0;
        for (auto& npc : npcs) {
            if (npc->getX() > maxX) maxX = npc->getX();
            if (npc->getY() > maxY) maxY = npc->getY();
        }

        bool direct = (maxX < size && maxY < size);

        for (auto& npc : npcs) {
            int gx, gy;

            if (direct) {
                gx = npc->getX();
                gy = npc->getY();
            } else {
                gx = npc->getX() * (size - 1) / 1000;
                gy = npc->getY() * (size - 1) / 1000;
            }

            if (gx < 0) gx = 0;
            if (gx >= size) gx = size - 1;
            if (gy < 0) gy = 0;
            if (gy >= size) gy = size - 1;

            char c = npc->getType() == "Knight"   ? 'K'
                   : npc->getType() == "Squirrel" ? 'S'
                   : 'P';

            grid[size - 1 - gy][gx] = c;
        }
    }

    std::cout << "MAP (" << size << "x" << size << ")\n";
    for (auto& row : grid) {
        for (char c : row) std::cout << c << ' ';
        std::cout << "\n";
    }
}
