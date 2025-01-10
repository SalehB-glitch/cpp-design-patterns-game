#pragma once

#include "Character.h"

class RiskTaking : public Character {
public:
    std::string getType() const override {
        return "RiskTaking";
    }
};