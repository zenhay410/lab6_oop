#ifndef FIGHTOBSERVER_H
#define FIGHTOBSERVER_H

#include <string>
#include <fstream>
#include <iostream>
#include <filesystem>

class FightObserver {
public:
    virtual ~FightObserver() = default;

    virtual void onFight(const std::string& attacker,
                         const std::string& victim,
                         const std::string& attackerType,
                         const std::string& victimType,
                         int ax, int ay,
                         int bx, int by,
                         double dist,
                         double range,
                         int aliveBefore,
                         int aliveAfter) = 0;
};

class ConsoleObserver : public FightObserver {
private:
    size_t counter = 0;

public:
    void onFight(const std::string& a, const std::string& b,
                 const std::string& at, const std::string& bt,
                 int ax, int ay,
                 int bx, int by,
                 double dist, double range,
                 int before, int after) override
    {
        ++counter;
        std::cout << "[BATTLE #" << counter << "] "
                  << at << " " << a << " killed "
                  << bt << " " << b
                  << " dist=" << dist
                  << " before=" << before
                  << " after=" << after
                  << "\n";
    }
};

class FileObserver : public FightObserver {
private:
    std::ofstream f;
    size_t counter = 0;

public:
    FileObserver() {
        std::filesystem::create_directories("bin");
        f.open("bin/log.txt", std::ios::out | std::ios::app);
    }

    void onFight(const std::string& a, const std::string& b,
                 const std::string& at, const std::string& bt,
                 int ax, int ay,
                 int bx, int by,
                 double dist, double range,
                 int before, int after) override
    {
        if (!f.is_open()) return;
        ++counter;
        f << "[BATTLE #" << counter << "] "
          << at << " " << a << " (" << ax << "," << ay << ") "
          << "killed "
          << bt << " " << b << " (" << bx << "," << by << ") "
          << "dist=" << dist
          << " before=" << before
          << " after=" << after << "\n";
        f.flush();
    }
};

#endif
