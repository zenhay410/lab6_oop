#include <iostream>
#include "Game/DungeonEditor.h"

int main() {
    DungeonEditor editor;

    while (true) {
        std::cout << "\n=== Dungeon Editor ===\n"
                  << "1. Add NPC\n"
                  << "2. Save\n"
                  << "3. Load\n"
                  << "4. Show NPCs\n"
                  << "5. Start battle\n"
                  << "6. Show map\n"
                  << "7. Exit\n"
                  << "Choose: ";

        int cmd;
        std::cin >> cmd;

        if (cmd == 1) {
            std::string type, name;
            int x, y;
            std::cout << "Type (Knight/Squirrel/Pegasus): ";
            std::cin >> type;
            std::cout << "Name: ";
            std::cin >> name;
            std::cout << "X: ";
            std::cin >> x;
            std::cout << "Y: ";
            std::cin >> y;

            if (editor.addNPC(type, name, x, y))
                std::cout << "NPC added.\n";
            else
                std::cout << "Invalid NPC or coordinates.\n";

        } else if (cmd == 2) {
            std::string file;
            std::cout << "Filename: ";
            std::cin >> file;
            if (editor.saveToFile(file))
                std::cout << "Saved.\n";
            else
                std::cout << "Save failed.\n";

        } else if (cmd == 3) {
            std::string file;
            std::cout << "Filename: ";
            std::cin >> file;
            if (editor.loadFromFile(file))
                std::cout << "Loaded.\n";
            else
                std::cout << "Load failed.\n";

        } else if (cmd == 4) {
            editor.printAllNPCs();

        } else if (cmd == 5) {
            double range;
            std::cout << "Battle range: ";
            std::cin >> range;
            editor.startBattle(range);

        } else if (cmd == 6) {
            int size;
            std::cout << "Map size: ";
            std::cin >> size;
            editor.printMap(size);

        } else if (cmd == 7) {
            break;

        } else {
            std::cout << "Unknown command.\n";
        }
    }

    return 0;
}
