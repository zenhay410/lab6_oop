#ifndef NPCFACTORY_H
#define NPCFACTORY_H

#include <memory>
#include <string>
#include <sstream>
#include "NPC/NPC.h"
#include "NPC/Knight.h"
#include "NPC/Squirrel.h"
#include "NPC/Pegasus.h"

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(const std::string& type,
                                          const std::string& name,
                                          int x, int y) {
        if (type == "Knight") {
            return std::make_shared<Knight>(name, x, y);
        } else if (type == "Squirrel") {
            return std::make_shared<Squirrel>(name, x, y);
        } else if (type == "Pegasus") {
            return std::make_shared<Pegasus>(name, x, y);
        }
        return nullptr;
    }

    static std::shared_ptr<NPC> loadFromString(const std::string& line) {
        std::istringstream iss(line);
        std::string type, name;
        int x, y;
        if (iss >> type >> name >> x >> y) {
            return createNPC(type, name, x, y);
        }
        return nullptr;
    }

    static std::string saveToString(const NPC& npc) {
        std::ostringstream oss;
        oss << npc.getType() << " " << npc.getName()
            << " " << npc.getX() << " " << npc.getY();
        return oss.str();
    }
};

#endif
