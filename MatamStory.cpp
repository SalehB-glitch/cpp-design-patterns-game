#include "MatamStory.h"
#include "Utilities.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>


std::unique_ptr<Character> MatamStory::createCharacter(const std::string& characterType) {
    if (characterType == "Responsible") {
        return std::make_unique<Responsible>();
    } else if (characterType == "RiskTaking") {
        return std::make_unique<RiskTaking>();
    }
    return nullptr;
}

std::vector<string> MatamStory::extractPack(std::vector<string> words,int index)
{
    std::vector<string> pack;
    int size = 2;
    int members = 0;
    try
    {
        size_t pos;
        members = std::stoi(words[index + 1], &pos);
        if (pos != words[index + 1].length() || members < 0) {
            throw std::invalid_argument("Invalid Events File");
        }
        for(std::vector<std::string>::size_type i = index + 2;i < words.size() && members > 0;){
            if(words[i] == "Pack"){
                members--;
                int tempmembers = std::stoi(words[i + 1], &pos);
                if (pos != words[i + 1].length() || tempmembers < 0) {
                    throw std::invalid_argument("Invalid Events File");
                }
                if(tempmembers < 2){
                    throw std::invalid_argument("Invalid Events File");
                }
                members += tempmembers;
                size += 2;
                i += 2;
            }else{
                members--;
                size++;
                i++;
            }
            }
            if(members > 0){
                throw std::invalid_argument("Invalid Events File");
            }
            for(int i = 0;i < size;i++){
                pack.push_back(words[index + i]);
            }
            return pack;
    }
    catch(const std::exception& e)
    {
       throw std::invalid_argument("Invalid Events File");
    }

}

unique_ptr<Pack> MatamStory::createPack(std::vector<string> pack)
{
    int power = 0;
    int loot = 0;
    int damage = 0;
    int counter = 0;
    int balrogCounter = 0;
    Balrog balrog2;
    try
    {
        // size_t pos;
        // Balrog balrog2;
        // counter = std::stoi(pack[1], &pos);
        // if (pos != pack[1].length() || counter < 0) {
        //     throw std::invalid_argument("Invalid Events File");
        // }
        
        for(std::vector<std::string>::size_type i = 0;i < pack.size();){
            if(pack[i] == "Pack")
            {
                i += 2;
            }else{
                if(pack[i] == "Balrog"){
                   counter++;
                   Balrog balrog;
                   power += balrog.getPower();
                   loot += balrog.getLoot();
                   damage += balrog.getDamage();
                   balrogCounter++;

            }else if(pack[i] == "Slime"){
                counter++;
                Slime slime;
                power += slime.getPower();
                loot += slime.getLoot();
                damage += slime.getDamage();

            }else if(pack[i] == "Snail"){
                counter++;
                Snail snail;
                power += snail.getPower();
                loot += snail.getLoot();
                damage += snail.getDamage();

            }else{
                throw std::invalid_argument("Invalid Events File");
            }
            i++;
        }
    }
    // if(balrogCounter > 0)
    //     {
    //        balrog2.powerMultiply(balrogCounter * 2);
    //     }
    }catch(const std::exception& e)
    {
        throw std::invalid_argument("Invalid Events File");
    }   
     return std::make_unique<Pack>(power, loot, damage, counter, balrogCounter);
}


MatamStory::MatamStory(std::istream& eventsStream, std::istream& playersStream) {

    /*===== TODO: Open and read events file =====*/
    std::vector<string> events;
    string event;
    while(eventsStream >> event){
        events.push_back(event);
    }
    if(events.size() < 2){
        throw std::invalid_argument("Invalid Events File");
    }
    try
    {
       for(std::vector<std::string>::size_type i = 0;i < events.size() ;){
           if(events[i] == "SolarEclipse"){
               m_events.push_back(std::make_unique<SolarEclipse>());
               i++;
           }else if(events[i] == "PotionsMerchant"){
               m_events.push_back(std::make_unique<PotionsMerchant>());
               i++;
           }else if(events[i] == "Slime"){
               m_events.push_back(std::make_unique<Slime>());
               i++;
           }else if(events[i] == "Snail"){
               m_events.push_back(std::make_unique<Snail>());
               i++;
           }else if(events[i] == "Balrog"){
               m_events.push_back(std::make_unique<Balrog>());
               i++;
           }else if(events[i] == "Pack"){
               std::vector<string> pack = extractPack(events,i);
               m_events.push_back(createPack(pack));
               i += pack.size();
           }else{
               throw std::invalid_argument("Invalid Events File");
           }
       }
    }
    catch(const std::exception& e)
    {
        throw std::invalid_argument("Invalid Events File");
    }
    

    /*==========================================*/


    /*===== TODO: Open and Read players file =====*/
    string name,role,character;
    while(playersStream >> name >> role >> character){
        try{
            if (name.length() > 15 || name.length() < 3){
             throw std::invalid_argument("Invalid Players File");
            }
    for (std::string::size_type i = 0; i < name.length(); ++i) {
        if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z'))) {
            throw std::invalid_argument("Invalid Players File");
        }
    }
            if(role == "Warrior"){
            m_players.push_back(std::make_unique<Warrior>(name, createCharacter(character)));
        }else if(role == "Magician"){
            m_players.push_back(std::make_unique<Magician>(name, createCharacter(character)));
        }else if(role == "Archer"){
            m_players.push_back(std::make_unique<Archer>(name, createCharacter(character)));
        }
        }
        catch(std::invalid_argument& e){
           throw std::invalid_argument("Invalid Players File");
        }

    }
    if(m_players.size() > 6 || m_players.size() < 2){
        throw std::invalid_argument("Invalid Players File");
    }
    /*============================================*/
    this->m_turnIndex = 1;
    this->winner = false;
}

void MatamStory::playTurn(Player& player) {

    /**
     * Steps to implement (there may be more, depending on your design):
     * 1. Get the next event from the events list
     * 2. Print the turn details with "printTurnDetails"
     * 3. Play the event
     * 4. Print the turn outcome with "printTurnOutcome"
    */
    unique_ptr<Event> event = std::move(m_events.front());
    m_events.pop_front();
    printTurnDetails(m_turnIndex, player, *event);
    printTurnOutcome(event->playEvent(player));
    // Check if the event is of type Pack and adjust Balrog power

    if(player.getLevel() == MAX_TURNS){
        winner = true;
    }
    m_events.push_back(std::move(event));
    m_turnIndex++;
}

void MatamStory::playRound() {

    printRoundStart();

    /*===== TODO: Play a turn for each player =====*/
    for (const auto& player : m_players) {
        if(!player->isKnockedOut())
        playTurn(*player);
    }
    /*=============================================*/

    printRoundEnd();

    printLeaderBoardMessage();

    /*===== TODO: Print leaderboard entry for each player using "printLeaderBoardEntry" =====*/
    std::vector<std::unique_ptr<Player>> sortedPlayers = getSortedPlayers();
       for(unsigned int i = 0; i < sortedPlayers.size(); i++){
           printLeaderBoardEntry(i + 1, *sortedPlayers[i]);
       }
    /*=======================================================================================*/

    printBarrier();
}

bool MatamStory::isGameOver() const {
    /*===== TODO: Implement the game over condition =====*/
    if(winner){
        return true;
    }
    for(const auto& player : m_players){
        if(!player->isKnockedOut()){
            return false;
        }
    }
    return true;
    /*===================================================*/
}

void MatamStory::play() {
    printStartMessage();
    /*===== TODO: Print start message entry for each player using "printStartPlayerEntry" =====*/
    int playerIndex = 1;
    for (const auto& player : m_players) {
        printStartPlayerEntry(playerIndex, *player);
        playerIndex++;
    }
    /*=========================================================================================*/
    printBarrier();

    while (!isGameOver()) {
        playRound();
    }

    printGameOver();
    /*===== TODO: Print either a "winner" message or "no winner" message =====*/
    if (winner) {
        std::vector<std::unique_ptr<Player>> sortedPlayers = getSortedPlayers();
        printWinner(*sortedPlayers[0]);
    } else {
        printNoWinners();
    }
    /*========================================================================*/
}

///  ////////////////////////////////////////////////////////////////////////
bool comparePlayers(const std::unique_ptr<Player>& a, const std::unique_ptr<Player>& b) {
    if (a->getLevel() != b->getLevel()) {
        return a->getLevel() > b->getLevel(); 
    }
    if (a->getCoins() != b->getCoins()) {
        return a->getCoins() > b->getCoins(); 
    }
    return a->getName() < b->getName(); 
}
std::vector<std::unique_ptr<Player>> MatamStory::getSortedPlayers() const {
    
    std::vector<std::unique_ptr<Player>> sortedPlayers;
    for (const auto& player : m_players) {
        sortedPlayers.push_back(player->clone());
    }

    
    std::sort(sortedPlayers.begin(), sortedPlayers.end(), comparePlayers);

    return sortedPlayers;
}

