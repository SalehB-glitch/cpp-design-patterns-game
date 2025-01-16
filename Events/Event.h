
#pragma once

#include "../Players/Player.h"
/*
#include "Encounter.h"
#include "Barlog.h"
#include "Slime.h"
#include "Snail.h"
#include "SolarEclipse.h"
#include "PotionsMerchant.h"
#include "Pack.h"
*/
class Event {
public:
     virtual ~Event() = default;

    /**
     * Gets the description of the event
     *
     * @return - the description of the event
    */
    virtual string getDescription() const = 0;
    virtual string playEvent(Player& player) = 0;

 };
