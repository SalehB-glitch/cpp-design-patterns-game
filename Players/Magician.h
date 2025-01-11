#pragma once

#include "Player.h"

class Magician : public Player {
public:
    Magician(string name, unique_ptr<Character> character)
        : Player(std::move(name), std::move(character)) {}

    ~Magician() override = default;

    string getRole() const override {
        return "Magician";
    }

    string playSolarEclipse(int buff) override {
        setForce(getForce() + buff);
        return getSolarEclipseMessage(*this,buff);
    }
};