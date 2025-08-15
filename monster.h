#pragma once

#include "Enemy.h" 
#include "spaceship.h"

using namespace std;

class Monster : public Enemy {
private:
    int hp; // health points
    Clock beamClock; 
    bool isFiring; 
    RectangleShape hpBar;
    int direction;
    const Player& player; 
    RectangleShape lightningBeam; 
    Vector2f lastPlayerPosition;
    float beamLength;

public:
    Monster(float startX, float startY, float speed, int level, const Player& player)
        : Enemy("External/img/MyMonster1.png", startX, startY, speed, level), hp(100), isFiring(false), direction(1), player(player) {
        sprite.setScale(1.0f, 1.0f); // dont change scale or sprite T_T

        hpBar.setSize(Vector2f(800, 30)); 
        hpBar.setFillColor(Color::Red);
        hpBar.setPosition(200, 10);

        // Initialize the lightning beam
        lightningBeam.setSize(Vector2f(100.0f, 5.0f));

        lightningBeam.setFillColor(sf::Color(255,255,150,255)); 

    }

    int getScore() override {
        return 40;
    }

    void update(const Time& deltaTime) override 
    {
        float dtSeconds = deltaTime.asSeconds();

        // move horizontally
        sprite.move(speed * dtSeconds * direction, 0);

        // checking if the monster reached the window edges
        if (sprite.getPosition().x <= 0) {
            direction = 1; // changes direction to right
        }
        else if (sprite.getPosition().x + sprite.getGlobalBounds().width >= 1200) {
            direction = -1; // changes direction to left
        }

        // fire beam continuously for 3 seconds every 2 seconds
        if (!isFiring && beamClock.getElapsedTime().asSeconds() >= 2.0f) {
            isFiring = true;
            beamClock.restart();

            lastPlayerPosition = player.getPosition();
            beamLength = 0.0f; 
        }

        // stops firing beam after 3 seconds
        if (isFiring && beamClock.getElapsedTime().asSeconds() >= 3.0f) {
            isFiring = false;
        }

        if (isFiring) {
            Vector2f direction = lastPlayerPosition - sprite.getPosition();
            direction = Vector2f(direction.x / std::sqrt(direction.x * direction.x + direction.y * direction.y),
                direction.y / std::sqrt(direction.x * direction.x + direction.y * direction.y));

            float beamSpeed = 200.0f; 

            Vector2f beamOffset(sprite.getGlobalBounds().width / 2 + 25, sprite.getGlobalBounds().height / 2);
            lightningBeam.setPosition(sprite.getPosition() + beamOffset);

            beamLength += beamSpeed * dtSeconds;
            lightningBeam.setSize(Vector2f(beamLength, 50.0f)); 

            float rotation = std::atan2(direction.y, direction.x) * 180 / PI;
            lightningBeam.setRotation(rotation); // rotates lightning beam towards the player
        }
    }

    void draw(RenderWindow& window) override {
        Enemy::draw(window);

        Font font;
        font.loadFromFile("External/font/arial1.ttf");

        // Draw HP bar
        hpBar.setSize(Vector2f(hp * 8, 30)); // adjuts size of bar depending on hp
        window.draw(hpBar);

        window.draw(lightningBeam);
    };

    void hitByBullet() override {
        hp -= 3;

        if (hp <= 0) {
            setAlive(false); 
        }
    }
    const RectangleShape& getLightningBeam() const {
        return lightningBeam;
    }

};
