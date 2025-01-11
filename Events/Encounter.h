#pragma once

#include "Event.h"

class Encounter : public Event {
private:
    int m_power;
    int m_loot;
    int m_damage;

public:
    Encounter(int power = 0, int loot = 0, int damage = 0)
        : m_power(power), m_loot(loot), m_damage(damage) {}


    int getPower() const { return m_power; }
    int getLoot() const { return m_loot; }
    int getDamage() const { return m_damage; }


    virtual string getType() const = 0;
    virtual string getDescription() const override{
        return getType() + "( power: " + std::to_string(getPower()) + ", loot: " + std::to_string(getLoot()) + ", damage: " + std::to_string(getDamage()) + ")";
    };

    virtual string playEvent(Player& player) override {
        return player.playEncounter(*this);
    }
};