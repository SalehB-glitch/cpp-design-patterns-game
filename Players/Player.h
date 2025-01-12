
#pragma once

#include <string>
#include <memory>

#include "Character.h"
#include "Responsible.h"
#include "RiskTaking.h"
#include "Warrior.h"
#include "Archer.h"
#include "Magician.h"


using std::string;
using std::unique_ptr;




std::unique_ptr<Character> createCharacter(const std::string& characterType) {
    if (characterType == "Responsible") {
        return std::make_unique<Responsible>();
    } else if (characterType == "RiskTaking") {
        return std::make_unique<RiskTaking>();
    }
    return nullptr;
}
class Player {
protected:
    string m_name;
    //string m_description;
    int m_level;
    int m_force;
    int m_healthPoints;
    int m_coins; 
    int m_maxHealthPoints;
    unique_ptr<Character> m_character;
public:




//////////////////////////  CONSTRUCTOR  //////////////////////////

Player(string name, unique_ptr<Character> character)
        : m_name(std::move(name)), m_level(1), m_force(10),
          m_healthPoints(100), m_coins(0), m_maxHealthPoints(100), m_character(std::move(character)) {}

    virtual ~Player() = default;
    virtual string getRole() const = 0;
    virtual int comaptPower() const {
        return m_force + m_level;
    }
    virtual string playSolarEclipse(int buff);
    virtual string playEncounter(const Encounter& monster);

    void heal(int amount);
    int getMaxHealthPoints() const;
    void decreaseCoins(int amount);
    Character& getCharacter() const ;
    void setForce(int force);
    void setHealthPoints(int healthPoints);
    void setCoins(int coins);
    void setLevel(int level);
    void setMaxHealthPoints(int maxHealthPoints);
    void setCharacter(unique_ptr<Character> character);
    bool isKnockedOut() const;

    //////////////////////////////////////////////////////////////

    /**
     * Gets the description of the player
     *
     * @return - description of the player
    */
    string getDescription() const;

    /**
     * Gets the name of the player
     *
     * @return - name of the player
    */
    string getName() const;

    /**
     * Gets the current level of the player
     *
     * @return - level of the player
    */
    int getLevel() const;

    /**
     * Gets the of force the player has
     *
     * @return - force points of the player
    */
    int getForce() const;

    /**
     * Gets the amount of health points the player currently has
     *
     * @return - health points of the player
    */
    int getHealthPoints() const;

    /**
     * Gets the amount of coins the player has
     *
     * @return - coins of the player
    */
    int getCoins() const;
};
