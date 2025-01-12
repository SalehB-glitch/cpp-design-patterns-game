#pragma once

#include "Character.h"
#include "Player.h"

class Player;

class RiskTaking : public Character {
public:
    RiskTaking() : Character() {}
    std::string getType() const override {
        return "RiskTaking";
    }
    //    virtual string playPotionsMerchant(Player& player, int cost, int heal) const = 0;

    std::string playPotionsMerchant(Player& player, int cost, int heal) const override {
        int counter = 0;
        if(player.getCoins() < cost){
            return getPotionsPurchaseMessage(player,counter);
        }
        if(player.getHealthPoints() < MINIMUM_HP){
            player.heal(heal);
            counter++;
            return getPotionsPurchaseMessage(player,counter);
        }
        
    }
};