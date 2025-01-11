#pragma once

#include "Event.h"

class SolarEclipse : public Event {
private:
    int m_buff;

public:
    SolarEclipse(int buff = 1)
        : m_buff(buff) {}

    string getDescription() const override {
        return "SolarEclipse";
    }
    int getBuff() const { return m_buff; }

    string playEvent(Player& player) override {
        return player.playSolarEclipse(this->m_buff);
    }
};