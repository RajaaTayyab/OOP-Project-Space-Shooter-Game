#pragma once

#include <SFML/Graphics.hpp>
#include "AddOns.h"
#include "spaceship.h"

class Danger : public AddOns {
public:
    Danger(const Vector2f& initialPos, const Vector2f& initialSpeed)
        : AddOns("External/img/danger.png", initialSpeed) 
    {
        setPosition(initialPos);
    }

    void ApplyEffect(Player*& player) override
    {
        cout << "Danger" << endl;
        player->decreaseLives();
        exists = false;
    }

    // no need to update
    virtual void updateEffect(Player*& player) {}
};
