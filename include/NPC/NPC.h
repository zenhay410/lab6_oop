#ifndef NPC_H
#define NPC_H

#include <string>
#include <cmath>

class NPC {
protected:
    std::string name;
    int x;
    int y;

public:
    NPC(const std::string& n, int px, int py)
        : name(n), x(px), y(py) {}

    virtual ~NPC() = default;

    const std::string& getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }

    virtual std::string getType() const = 0;
    virtual bool canAttack(const NPC* other) const = 0;

    double distanceTo(const NPC& o) const {
        return std::sqrt((x - o.x)*(x - o.x) + (y - o.y)*(y - o.y));
    }
};

#endif
