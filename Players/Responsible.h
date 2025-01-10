#pragma once

#include "Job.h"

class RiskTaking : public Job {
public:
    std::string getRole() const override {
        return "Responsible";
    }
};