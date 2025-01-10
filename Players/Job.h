#pragma once

#include <string>

class Job {
public:
    virtual ~Job() = default;
    virtual std::string getRole() const = 0;
};