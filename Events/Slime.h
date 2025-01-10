#pragma once

#include "Encounter.h"

class Slime : public Encounter {
public:
    Slime() : Encounter(12, 5, 22) {}

    string getType() const override {
        return "Slime";
    }
};