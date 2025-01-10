#pragma once

#include "Player.h"

class Warrior : public Player {
public:
    Warrior(string name, unique_ptr<Character> character)
        : Player(std::move(name),std::move(character)) {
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
    
};