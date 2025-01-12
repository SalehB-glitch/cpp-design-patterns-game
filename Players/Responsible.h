#pragma once

#include "Character.h"

class Responsible : public Character {
public:
    Responsible() : Character() {}
    std::string getType() const override {
        return "Responsible";
    }
    std::string playPotionsMerchant(Player& player, int cost, int heal) const override {
        int counter = 0;
        if(player.getCoins() < cost){
            return getPotionsPurchaseMessage(player,counter);
        }
        if(player.getHealthPoints() == player.getMaxHealthPoints()){
            return getPotionsPurchaseMessage(player,counter);
        }
        while(player.getHealthPoints() < player.getMaxHealthPoints() && player.getCoins() >= cost){
            player.heal(heal);
            player.decreaseCoins(cost);
            counter++;
        }
        return getPotionsPurchaseMessage(player,counter); 
    }
};