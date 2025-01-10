#pragma once

#include <string>

class Character {
public:
    virtual ~Character() = default;
    virtual std::string getType() const = 0;
};


