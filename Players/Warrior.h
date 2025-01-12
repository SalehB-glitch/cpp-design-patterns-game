#pragma once
#include "Player.h"

using std::string;

class Player;
class Warrior : public Player {
public:
    static const int MINIMUM_DAMAGE = 10;

    Warrior(string name, std::unique_ptr<Character> character)
        : Player(name,std::move(character)) {
            m_healthPoints = 150;
            m_maxHealthPoints = 150;
        }

    ~Warrior() override = default;

    string getRole() const override {
        return "Warrior";
    }

    int comaptPower() const override {
        return m_force * 2 + m_level;
    }
    
    string playEncounter(const Encounter& monster) override {
        if(comaptPower() > monster.getPower()){
            m_coins += monster.getLoot();
            m_healthPoints -= MINIMUM_DAMAGE;
            return getEncounterWonMessage(*this,monster.getLoot());
        }
        else{
            m_healthPoints -= monster.getDamage();
            return getEncounterLostMessage(*this,monster.getLoot());
        }
    }
};