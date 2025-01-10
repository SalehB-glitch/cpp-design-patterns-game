#pragma once

#include "Encounter.h"

class Snail : public Encounter {
public:
    Snail() : Encounter(5, 2, 10) {}

    string getType() const override {
        return "Snail";
    }
};