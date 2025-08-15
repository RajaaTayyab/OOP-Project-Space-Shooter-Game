// GammaInvader.h
#pragma once
#include "Invader.h"
#include <ctime> 

class GammaInvader : public Invader {
public:
    GammaInvader(float startX, float startY, int level, float speed)
        : Invader("External/img/gamma.png", "External/img/PNG/Effects/fire01.png", startX, startY, 2.0f, level, speed) {
        srand(static_cast<unsigned>(time(0)));
    }

    int getScore() override {
        return 30 * level; // add * level later
    }

    void dropBomb() override {
        float randomDelay = static_cast<float>(rand() % 4000 + 1000) / 1000.0f;

        if (bombClock.getElapsedTime().asSeconds() >= bombInterval + randomDelay) {
            bombs.push_back(Bomb(position.x, position.y, "External/img/PNG/Effects/fire01.png"));
            bombClock.restart();
        }
    }
};