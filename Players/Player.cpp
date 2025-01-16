#include "Player.h"
#include "RiskTaking.h"
#include "Responsible.h"
#include <stdexcept>


#include "../Events/Encounter.h"

using std::string;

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

void Player::setForce(int force) {
    m_force = force;
}

void Player::setHealthPoints(int healthPoints) {
    m_healthPoints = healthPoints;
}

void Player::setCoins(int coins) {
    m_coins = coins;
}

void Player::setLevel(int level) {
    m_level = level;
}

void Player::setMaxHealthPoints(int maxHealthPoints) {
    m_maxHealthPoints = maxHealthPoints;
}

void Player::setCharacter(unique_ptr<Character> character) {
    m_character = move(character);
}

Character& Player::getCharacter() const {
        return *m_character;
}


string Player::playSolarEclipse(int buff){
    setForce(getForce() - buff);
    return getSolarEclipseMessage(*this,buff);
}

string Player::playEncounter(const Encounter& monster){
   if(comaptPower() > monster.getPower()){
       m_coins += monster.getLoot();
       m_level++;
       return getEncounterWonMessage(*this,monster.getLoot());
   } else {
       m_healthPoints -= monster.getDamage();
       return getEncounterLostMessage(*this,monster.getDamage());
   }
}

bool Player::isKnockedOut() const {
    return m_healthPoints <= 0;
}
/*
std::unique_ptr<Character> createCharacter(const std::string& characterType) {
    if (characterType == "Responsible") {
        return std::make_unique<Responsible>();
    } else if (characterType == "RiskTaking") {
        return std::make_unique<RiskTaking>();
    }
    return nullptr;
}
*/