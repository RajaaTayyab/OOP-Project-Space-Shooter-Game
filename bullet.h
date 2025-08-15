#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include "enemy.h"

using namespace sf;
using namespace std;

class Bullet {
private:
    Vector2f position;
    Vector2f velocity;
    Texture texture;
    Sprite sprite;
    bool penetrate;

public:
    Bullet(float startX, float startY) : position(startX, startY), velocity(0, -2.0f), penetrate(false)
    {
        if (!texture.loadFromFile("External/img/PNG/Lasers/laserBlue14.png"))
        {
            cerr << "Failed to load bullet texture" << endl;
            throw runtime_error("Failed to load bullet texture");
        }
        sprite.setTexture(texture);
        sprite.setPosition(position);
    }
    // 2 constructors used at different places
    Bullet(float startX, float startY, float deltaX, float deltaY)
        : position(startX, startY), velocity(deltaX, deltaY), penetrate(false) 
    {
        if (!texture.loadFromFile("External/img/PNG/Lasers/laserBlue14.png")) 
        {
            cerr << "Failed to load bullet texture" << endl;
            throw runtime_error("Failed to load bullet texture");
        }
        sprite.setTexture(texture);
        sprite.setPosition(position);
    }

    ~Bullet() {}

    void move() {
        position += velocity;
        sprite.setPosition(position);
    }

    void setPenetrate(bool penetrateValue) {
        penetrate = penetrateValue;
    }

    bool getPenetrate() const {
        return penetrate;
    }

    void draw(RenderWindow& window) const {
        if (texture.getSize().x > 0 && texture.getSize().y > 0) {
            window.draw(sprite);
        }
        else {
            cerr << "Error: Invalid bullet texture" << endl;
        }
    }

    bool isOutOfBounds(float windowTop) const {
        return position.y < windowTop;
    }

    Vector2f getPosition() const {
        return position;
    }

    FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    bool checkCollision(const Enemy& enemy) const {
        FloatRect enemyBounds = enemy.getBounds();
        FloatRect bulletBounds = sprite.getGlobalBounds();
        return bulletBounds.intersects(enemyBounds);
    }
};
