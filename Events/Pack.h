#pragma once

#include "Encounter.h"

class Pack : public Encounter {
    int m_count;
public:
    Pack(int power, int loot, int damage,int count) : Encounter(power, loot, damage),m_count(count) {}

    string getType() const override {
        return "Pack";
    }
    virtual string getDescription() const override {
        return "pack of" + std::to_string(m_count) + "members (power: " + std::to_string(getPower()) + ", loot: " + std::to_string(getLoot()) + ", damage: " + std::to_string(getDamage()) + ")";
    };
};