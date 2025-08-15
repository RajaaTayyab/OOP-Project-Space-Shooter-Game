#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>

using namespace sf;
using namespace std;

class Enemy {
protected:
    Sprite sprite;
    Texture texture;
    Vector2f position;
    float speed;
    int level;
    bool alive;

public:
    Enemy(const string& texturePath, float startX, float startY, float speed, int level)
        : position(startX, startY), speed(speed), level(level)
    {
        if (!texture.loadFromFile(texturePath)) 
        {
            cerr << "Failed to load enemy texture" << endl;
        }
        sprite.setTexture(texture);
        sprite.setPosition(position);
    }

    virtual ~Enemy() {}

    virtual int getScore() = 0;
    virtual void hitByBullet() {
        // overriden in derived classes
    }

    virtual void draw(RenderWindow& window) {
        window.draw(sprite);
    }

    FloatRect getBounds() const 
    {
        return sprite.getGlobalBounds();
    }

    Vector2f getPosition() const
    {
        return position;
    }

    bool isAlive() const 
    {
        return alive;
    }

    void setAlive(bool isAlive) 
    {
        alive = isAlive;
    }

    virtual void update(const Time& deltaTime)
    {}


    virtual void update(const Time& deltaTime, RenderWindow& window)
    {}
};
