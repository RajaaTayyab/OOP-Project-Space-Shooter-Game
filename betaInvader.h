// BetaInvader.h
#pragma once
#include "Invader.h"
#include <ctime> 

class BetaInvader : public Invader {
public:
    BetaInvader(float startX, float startY, int level, float speed)
        : Invader("External/img/beta.png", "External/img/PNG/Effects/fire01.png", startX, startY, 2.0f, level, speed) {
        srand(static_cast<unsigned>(time(0)));
    }

    int getScore() override {
        return 20 * level; // add * level later
    }

    void dropBomb() override {
        // randomization
        float randomDelay = static_cast<float>(rand() % 5000) / 1000.0f;

        if (bombClock.getElapsedTime().asSeconds() >= bombInterval + randomDelay) {
            bombs.push_back(Bomb(position.x, position.y, "External/img/PNG/Effects/fire01.png"));
            bombClock.restart();
        }
    }
};