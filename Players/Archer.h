#pragma once
#include "Player.h"

class Archer : public Player {
public:
    Archer(string name, std::unique_ptr<Character> character)
        : Player(name, std::move(character)) {
            m_coins = 20;
        }

    ~Archer() override = default;

    string getRole() const override {
        return "Archer";
    }
};