#pragma once

#include <SFML/Graphics.hpp>
#include "AddOns.h"
#include "spaceship.h"

class Lives : public AddOns {
public:
    Lives(const Vector2f& initialPos, const Vector2f& initialSpeed)
        : AddOns("External/img/lives.png", initialSpeed)
    {
        setPosition(initialPos);
    }

    void ApplyEffect(Player*& player) override
    {
        player->increaseLives(1);
        exists = false;
    }
    virtual void updateEffect(Player*& player) {}
};
