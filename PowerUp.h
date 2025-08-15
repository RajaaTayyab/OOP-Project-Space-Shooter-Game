// powerUp.h
#pragma once

#include <SFML/Graphics.hpp> 
#include "AddOns.h"
#include "spaceship.h"

class PowerUp : public AddOns {
private:
    Clock effectClock;
    bool isEffectActive = false;
    const float Duration = 5.0f;
public:
    PowerUp(const Vector2f& initialPos, const Vector2f& initialSpeed)
        : AddOns("External/img/power_up.png", initialSpeed) {
        setPosition(initialPos); 
        exists = true;
        type = "powerup";
    }
    string getType() { return this->type; }
    virtual void ApplyEffect(Player*& player) override {
        cout << "u" << endl;
        if (!isEffectActive && exists)
        {
            player->setInvincible(true);
            player->enableMultiDirectionFire();
            player->setType("powerup");
            cout << "multi" << endl;
            effectClock.restart();
            isEffectActive = true;
            exists = false;
        }
    }
    void setEffect(bool e) { isEffectActive = false; }
    virtual bool getEffect() { return isEffectActive; }
    virtual void updateEffect(Player*& player) {
        cout << "y" << endl;
        //cout << player->getTime() << endl;
        if ( player->getTime() >= 5) {
            //player->setInvincible(false);
            player->disableMultiDirectionFire();
            player->setType("none");
            isEffectActive = false;
        }
    }

    void setPosition(const Vector2f& newPos) {
        position = newPos;
        sprite.setPosition(position);
    }
};
