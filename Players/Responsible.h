#pragma once

#include "Character.h"

class Responsible : public Character {
public:
    std::string getType() const override {
        return "Responsible";
    }
};