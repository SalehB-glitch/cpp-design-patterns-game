#pragma once
#include "Player.h"
class Utilities;
class Character {
public:
    static const int MINIMUM_HP = 50;
    Character() = default;
    virtual ~Character() = default;
    virtual std::string getType() const = 0;
    virtual std::string playPotionsMerchant(Player& player, int cost, int heal) const = 0;
};

/*
std::unique_ptr<Character> createCharacter(const std::string& characterType) {
    if (characterType == "Responsible") {
        return std::make_unique<Responsible>();
    } else if (characterType == "RiskTaking") {
        return std::make_unique<RiskTaking>();
    }
    return nullptr;
}
*/
