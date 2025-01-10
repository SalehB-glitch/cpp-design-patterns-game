#pragma once

#include "Encounter.h"

class Balrog : public Encounter {
public:
    Balrog() : Encounter(15, 100, 9001) {}

    string getType() const override {
        return "Barlog";
    }
};