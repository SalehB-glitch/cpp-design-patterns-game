#pragma once

#include "Player.h"
using std::string;

class Player;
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