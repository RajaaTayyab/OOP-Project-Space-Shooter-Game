#pragma once

#include <SFML/Graphics.hpp>
#include "AddOns.h"
#include "spaceship.h"

class Fire : public AddOns {
public:
    Fire(const sf::Vector2f& initialPos, const sf::Vector2f& initialSpeed)
        : AddOns("External/img/fire.png", initialSpeed) {
        setPosition(initialPos);
        exists = true;
        // type = "fire";
    }

    void ApplyEffect(Player*& player) override {
        cout << "Fire activated" << endl;
        exists = false;
    }

    virtual void updateEffect(Player*& player) {}

    void setPosition(const sf::Vector2f& newPos) {
        position = newPos;
        sprite.setPosition(position);
    }
};
