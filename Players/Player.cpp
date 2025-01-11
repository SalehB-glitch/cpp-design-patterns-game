#include "Player.h"

string Player::getDescription() const {
    return m_name + ", " + getRole() + " with" + m_character->getType() + "(" +
           std::to_string(m_level) + ", " + std::to_string(m_force) + ")";
}

string Player::getName() const {
    return m_name;
}

int Player::getLevel() const {
    return m_level;
}   

int Player::getForce() const {
    return m_force;
}

int Player::getHealthPoints() const {
    return m_healthPoints;
}

int Player::getCoins() const {
    return m_coins;
}


void Player::heal(int amount) {
        m_healthPoints += amount;
        if(m_healthPoints > m_maxHealthPoints){
            m_healthPoints = m_maxHealthPoints;
        }
}

int Player::getMaxHealthPoints() const {
    return m_maxHealthPoints;
}

void Player::decreaseCoins(int amount) {
    m_coins -= amount;
}