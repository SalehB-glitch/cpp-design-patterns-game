
#pragma once

#include "../Players/Player.h"

class Event {
public:
     virtual ~Event() = default;

    /**
     * Gets the description of the event
     *
     * @return - the description of the event
    */
    virtual string getDescription() const = 0;
    virtual string playEvent(Player& player) = 0;

 };


class PotionsMerchant : public Event {
private:
    int m_cost;
    int m_heal;

public:
static const int COST = 5;
static const int HEAL = 10;
    PotionsMerchant()
        : m_cost(COST), m_heal(HEAL) {}

    string getDescription() const override {
        return "PotionsMerchant";
    }

    int getCost() const { return m_cost; }
    int getHeal() const { return m_heal; }

    string playEvent(Player& player) override {
        return player.getCharacter().playPotionsMerchant(player, m_cost, m_heal);
    }
};


class SolarEclipse : public Event {
private:
    int m_buff;

public:
    SolarEclipse(int buff = 1)
        : m_buff(buff) {}

    string getDescription() const override {
        return "SolarEclipse";
    }
    int getBuff() const { return m_buff; }

    string playEvent(Player& player) override {
        return player.playSolarEclipse(this->m_buff);
    }
};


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
    void setPower(int power) { m_power = power; }

    virtual string getType() const = 0;
    virtual string getDescription() const override{
        return getType() + " (power " + std::to_string(getPower()) + ", loot " + std::to_string(getLoot()) + ", damage " + std::to_string(getDamage()) + ")";
    };

    virtual string playEvent(Player& player) override {
        return player.playEncounter(m_power,m_damage,m_loot);
    }
};

class Pack : public Encounter {
    int m_count;
    int m_balrogCounter = 0;
public:
    Pack(int power, int loot, int damage,int count,int balrogCounter) : Encounter(power, loot, damage),m_count(count),m_balrogCounter(balrogCounter) {}

    string getType() const override {
        return "Pack";
    }
    virtual string getDescription() const override {
        return "Pack of " + std::to_string(m_count) + " members (power " + std::to_string(getPower()) + ", loot " + std::to_string(getLoot()) + ", damage " + std::to_string(getDamage()) + ")";
    };

    int getBalrogCounter() const{
        return m_balrogCounter;
    }
    void powerUp() {
        setPower(getPower() + (getBalrogCounter() * 2));
    }

    virtual string playEvent(Player& player) override {
        int currpower = getPower();
        powerUp();
        return player.playEncounter(currpower,getDamage(),getLoot());
    }
    
};


class Slime : public Encounter {
public:
    Slime() : Encounter(12, 5, 25) {}

    string getType() const override {
        return "Slime";
    }
};


class Snail : public Encounter {
public:
    Snail() : Encounter(5, 2, 10) {}

    string getType() const override {
        return "Snail";
    }
};


class Balrog : public Encounter {
public:
    Balrog() : Encounter(15, 100, 9001) {}

    string getType() const override {
        return "Balrog";
    }
    void powerUp() {
        setPower(getPower() + 2);
    }
    virtual string playEvent(Player& player) override {
        int currpower = getPower();
        powerUp();
        return player.playEncounter(currpower,getDamage(),getLoot());
    }
    void powerMultiply(int mul) {
        setPower(getPower() + (mul * 2));
    }
};

