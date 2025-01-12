#pragma once

#include <string>
using std::string;
#include "../Utilities.h"
#include "Player.h"
std::string;

class Character {
public:
    static const int MINIMUM_HP = 50;
    Character() = default;
    virtual ~Character() = default;
    virtual std::string getType() const = 0;
    virtual std::string playPotionsMerchant(Player& player, int cost, int heal) const = 0;
};


