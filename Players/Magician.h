#pragma once

#include "Character.h"

class Warrior : public Character {
public:
    std::string getType() const override {
        return "Magician";
    }
};