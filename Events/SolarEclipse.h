#pragma once

#include "Event.h"

class SolarEclipse : public Event {
private:
    int m_buff;

public:
    SolarEclipse(int buff)
        : m_buff(buff) {}

    string getDescription() const override {
        return "SolarEclipse";
    }

    int getBuff() const { return m_buff; }
};