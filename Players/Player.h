
#pragma once

#include <string>
#include <memory>


using std::string;
using std::unique_ptr;


class Player;
class Character {
public:
    static const int MINIMUM_HP = 50;
    Character() = default;
    virtual ~Character() = default;
    virtual std::string getType() const = 0;
    virtual std::string playPotionsMerchant(Player& player, int cost, int heal) = 0;
    virtual std::unique_ptr<Character> clone() const = 0;
};

class Responsible : public Character {
public:
    Responsible();
    Responsible(const Responsible& other);
    std::string getType() const override;
    std::string playPotionsMerchant(Player& player, int cost, int heal)  override;
    std::unique_ptr<Character> clone() const override;
};



class RiskTaking : public Character {
public:
    RiskTaking();
    RiskTaking(const RiskTaking& other);
    std::string getType() const override;
    std::string playPotionsMerchant(Player& player, int cost, int heal)  override;
    std::unique_ptr<Character> clone() const override;
};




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
        : m_name(name), m_level(1), m_force(5),
          m_healthPoints(100), m_coins(10), m_maxHealthPoints(100), m_character(std::move(character)) {}

    virtual ~Player() = default;
    virtual string getRole() const = 0;
    virtual int comaptPower() const {
        return m_force + m_level;
    }
    virtual string playSolarEclipse(int buff);
    //virtual string playEncounter(const Encounter& monster);
    virtual string playEncounter(int power,int damage,int loot);
    virtual std::unique_ptr<Player> clone() const = 0;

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

    static const int ZEROBUFF = 0;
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





class Warrior : public Player {
public:
    static const int MINIMUM_DAMAGE = 10;
    
    Warrior(std::string name, std::unique_ptr<Character> character);
    Warrior(const Warrior& other); // Copy constructor

    ~Warrior() override = default;

    std::string getRole() const override;

    int comaptPower() const override;
    
    std::string playEncounter(int power,int damage,int loot) override;
    std::unique_ptr<Player> clone() const override;
};

class Archer : public Player {
public:
    Archer(std::string name, std::unique_ptr<Character> character);
    Archer(const Archer& other);
    ~Archer() override = default;

    std::string getRole() const override;
    std::unique_ptr<Player> clone() const override;
};


class Magician : public Player {
public:
    Magician(std::string name, std::unique_ptr<Character> character);
    Magician(const Magician& other);
    ~Magician() override = default;

    std::string getRole() const override;

    std::string playSolarEclipse(int buff) override;
    std::unique_ptr<Player> clone() const override;
};
