#pragma once

#include <SFML/Graphics.hpp>
#include "spaceship.h"
#include <iostream>

using namespace sf;
using namespace std;

class Bomb {
private:
    Vector2f position;
    float speed;
    Texture texture;
    Sprite sprite;

public:
    Bomb(float startX, float startY, const string& texturePath) : position(startX + 30, startY), speed(1.0f) {
        if (!texture.loadFromFile(texturePath)) {
            cerr << "Failed to load bomb texture" << endl;
        }
        sprite.setTexture(texture);
        sprite.setPosition(position);
    }

    void move() {
        position.y += speed;
        sprite.setPosition(position);
        // cout << "\nmove test";
    }

    void draw(RenderWindow& window) const {
        window.draw(sprite);
    }

    bool isOutOfBounds(float windowTop) const {
        return position.y > windowTop;
    }

    FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    bool checkCollision(const Player& player) const {
        FloatRect playerBounds = player.sprite.getGlobalBounds();
        FloatRect bombBounds = sprite.getGlobalBounds();
        return bombBounds.intersects(playerBounds);
    }

};
