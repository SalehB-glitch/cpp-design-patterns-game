#pragma once

#include "Player.h"
using std::string;


class Player;
class Magician : public Player {
public:
    Magician(string name, std::unique_ptr<Character> character)
        : Player(name, std::move(character)) {}

    ~Magician() override = default;

    string getRole() const override {
        return "Magician";
    }

    string playSolarEclipse(int buff) override {
        setForce(getForce() + buff);
        return getSolarEclipseMessage(*this,buff);
    }
};