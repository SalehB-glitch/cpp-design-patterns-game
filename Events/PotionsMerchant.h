#pragma once

#include "Event.h"

class PotionsMerchant : public Event {
private:
    int m_cost;
    int m_heal;

public:
    PotionsMerchant(int cost, int heal)
        : m_cost(cost), m_heal(heal) {}

    string getDescription() const override {
        return "PotionsMerchant";
    }

    int getCost() const { return m_cost; }
    int getHeal() const { return m_heal; }

    string playEvent(Player& player) override {
        return player.getCharacter().playPotionsMerchant(player, m_cost, m_heal);
    }
};