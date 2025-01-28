
#pragma once

#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
#include<stdexcept>
#include <cctype>

#include "Players/Player.h"
#include "Events/Event.h"


/*
bool isNumber(const std::string& str) {
    return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
}
*/

class MatamStory{
private:
    unsigned int m_turnIndex;
    std::vector<std::unique_ptr<Player>> m_players;
    std::deque<std::unique_ptr<Event>> m_events;
    bool winner;

    //////////////////////////////////////////////////////////////////
     static const int MAX_TURNS = 10;
     //static bool comparePlayers(const std::unique_ptr<Player>& a, const std::unique_ptr<Player>& b);

     //////////////////////////////////////////////////////////////////
    /**
     * Playes a single turn for a player
     *
     * @param player - the player to play the turn for
     *
     * @return - void
    */
    void playTurn(Player& player);

    /**
     * Plays a single round of the game
     *
     * @return - void
    */
    void playRound();

    /**
     * Checks if the game is over
     *
     * @return - true if the game is over, false otherwise
    */
    bool isGameOver() const;

    std::unique_ptr<Character> createCharacter(const std::string& characterType);
    std::vector<string> extractPack(std::vector<string> words,int index);
    unique_ptr<Pack> createPack(std::vector<string> pack);
public:
    /**
     * Constructor of MatamStory class
     *
     * @param eventsStream - events input stream (file)
     * @param playersStream - players input stream (file)
     *
     * @return - MatamStory object with the given events and players
     *
    */
    MatamStory(std::istream& eventsStream, std::istream& playersStream);

    /**
     * Plays the entire game
     *
     * @return - void
    */
    void play();

    std::vector<std::unique_ptr<Player>> getSortedPlayers() const;
    

};
