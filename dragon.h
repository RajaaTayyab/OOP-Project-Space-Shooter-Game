#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Enemy.h"
#include "spaceship.h"
#include "fireball.h"

using namespace sf;
using namespace std;

class Dragon : public Enemy {
private:
    int hp;
    Clock fireClock;
    bool isFiring;
    vector<Fireball> fireballs;
    const Player& player;

public:
    Dragon(float startX, float startY, float speed, int level, const Player& player)
        : Enemy("External/img/dragon.png", startX, startY, speed, level), hp(10000), isFiring(false), player(player)
    {
    }

    int getScore() override {
        return 50;
    }

    void update(const sf::Time& deltaTime) override {
        float dtSeconds = deltaTime.asSeconds();

        // fire for 5 seconds after a random interval
        if (!isFiring && fireClock.getElapsedTime().asSeconds() >= 5.0f) {
            isFiring = true;
            fireClock.restart();
        }

        if (isFiring && fireClock.getElapsedTime().asSeconds() <= 5.0f) {
            // fires in the player's direction
            Vector2f playerPosition = player.getPosition();
            Vector2f dragonPosition = getPosition(); 

            Vector2f direction = playerPosition - dragonPosition;

            direction = direction / std::sqrt(direction.x * direction.x + direction.y * direction.y);

            fireballs.emplace_back(dragonPosition, direction, 400.0f);
        }
        else {
            isFiring = false;
        }

        // Update fireballs
        for (auto& fireball : fireballs) {
            fireball.update(dtSeconds);
        }

        // Remove fireballs that are out of bounds
        fireballs.erase(std::remove_if(fireballs.begin(), fireballs.end(), [&](const Fireball& fireball) {
            return fireball.isOutOfBounds();
            }), fireballs.end());
    }

    void draw(sf::RenderWindow& window) override {
        // Draw fireballs
        for (const auto& fireball : fireballs) {
            fireball.draw(window);
        }

        window.draw(sprite);
    }

    void hitByBullet() override {
       // hp -= 1; // Decrease HP by 1 when hit by a bullet

        if (hp <= 0) {
            setAlive(false); // dead
        }
    }

};
