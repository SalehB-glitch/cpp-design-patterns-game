#include "Player.h"
#include "../Utilities.h"





string Player::getDescription() const {
    return m_name + ", " + getRole() + " with " + m_character->getType() + " character (level " +
           std::to_string(m_level) + ", force " + std::to_string(m_force) + ")";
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
    if(getForce() < 0){
        setForce(0);
        return getSolarEclipseMessage(*this,ZEROBUFF);
    }
    return getSolarEclipseMessage(*this,-buff);
}

string Player::playEncounter(int power,int damage,int loot){
   if(comaptPower() > power){
       m_coins += loot;
       m_level++;
       return getEncounterWonMessage(*this,loot);
   } else {
       m_healthPoints -= damage;
       if(m_healthPoints < 0){
           m_healthPoints = 0;
       }
       return getEncounterLostMessage(*this,damage);
   }
}

bool Player::isKnockedOut() const {
    return m_healthPoints <= 0;
}



/////////////////////////responsible///////////////////////////
Responsible::Responsible() : Character() {}

Responsible::Responsible(const Responsible& other) : Character(other) {}

std::string Responsible::getType() const {
    return "Responsible";
}

std::unique_ptr<Character> Responsible::clone() const {
    return std::make_unique<Responsible>(*this);
}

std::string Responsible::playPotionsMerchant(Player& player, int cost, int heal){
    int counter = 0;
    if (player.getCoins() < cost) {
        return getPotionsPurchaseMessage(player, counter);
    }
    if (player.getHealthPoints() == player.getMaxHealthPoints()) {
        return getPotionsPurchaseMessage(player, counter);
    }
    while (player.getHealthPoints() < player.getMaxHealthPoints() && player.getCoins() >= cost) {
        player.heal(heal);
        player.decreaseCoins(cost);
        counter++;
    }
    return getPotionsPurchaseMessage(player, counter);
}


/////////////////////////RiskTaking///////////////////////////
RiskTaking::RiskTaking() : Character() {}

RiskTaking::RiskTaking(const RiskTaking& other) : Character(other) {}

std::unique_ptr<Character> RiskTaking::clone() const {
    return std::make_unique<RiskTaking>(*this);
}


std::string RiskTaking::getType() const {
    return "RiskTaking";
}

std::string RiskTaking::playPotionsMerchant(Player& player, int cost, int heal){
    int counter = 0;
    if (player.getCoins() < cost) {
        return getPotionsPurchaseMessage(player, counter);
    }
    if (player.getHealthPoints() < MINIMUM_HP) {
        player.heal(heal);
        player.decreaseCoins(cost);
        counter++;
        return getPotionsPurchaseMessage(player, counter);
    }
    return getPotionsPurchaseMessage(player, counter); // Ensure a return statement is present
}


/////////////////////////warior///////////////////////////

Warrior::Warrior(std::string name, std::unique_ptr<Character> character)
    : Player(name, std::move(character)) {
    m_healthPoints = 150;
    m_maxHealthPoints = 150;
}

Warrior::Warrior(const Warrior& other)
    : Player(other.m_name,other.m_character->clone()) {
    m_level = other.m_level;
    m_force = other.m_force;
    m_healthPoints = other.m_healthPoints;
    m_coins = other.m_coins;
    m_maxHealthPoints = other.m_maxHealthPoints;
}

std::string Warrior::getRole() const {
    return "Warrior";
}

int Warrior::comaptPower() const {
    return m_force * 2 + m_level;
}

std::string Warrior::playEncounter(int power,int damage,int loot) {
    if (comaptPower() > power) {
        m_coins += loot;
        m_level++;
        m_healthPoints -= MINIMUM_DAMAGE;
        if(m_healthPoints < 0){
            m_healthPoints = 0;
        }
        return getEncounterWonMessage(*this, loot);
    } else {
        m_healthPoints -= damage;
        if(m_healthPoints < 0){
            m_healthPoints = 0;
        }   
        return getEncounterLostMessage(*this, damage);
    }
}

std::unique_ptr<Player> Warrior::clone() const {
    return std::make_unique<Warrior>(*this);
}



/////////////////////////archer///////////////////////////
Archer::Archer(std::string name, std::unique_ptr<Character> character)
    : Player(name, std::move(character)) {
    m_coins = 20;
}


Archer::Archer(const Archer& other)
    : Player(other.m_name,other.m_character->clone()) {
    m_level = other.m_level;
    m_force = other.m_force;
    m_healthPoints = other.m_healthPoints;
    m_coins = other.m_coins;
    m_maxHealthPoints = other.m_maxHealthPoints;
}

std::string Archer::getRole() const {
    return "Archer";
}

std::unique_ptr<Player> Archer::clone() const {
    return std::make_unique<Archer>(*this);
}


/////////////////////////magician///////////////////////////
Magician::Magician(std::string name, std::unique_ptr<Character> character)
    : Player(name, std::move(character)) {}

Magician::Magician(const Magician& other)
    : Player(other.m_name, other.m_character->clone()) {
    m_level = other.m_level;
    m_force = other.m_force;
    m_healthPoints = other.m_healthPoints;
    m_coins = other.m_coins;
    m_maxHealthPoints = other.m_maxHealthPoints;
}


std::string Magician::getRole() const {
    return "Magician";
}

std::string Magician::playSolarEclipse(int buff) {
    setForce(getForce() + buff);
    return getSolarEclipseMessage(*this, buff);
}

std::unique_ptr<Player> Magician::clone() const {
    return std::make_unique<Magician>(*this);
}
