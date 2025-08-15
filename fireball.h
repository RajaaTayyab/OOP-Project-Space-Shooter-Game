#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Enemy.h"
#include "spaceship.h"

using namespace sf;
using namespace std;

class Fireball {
private:
    CircleShape shape;
    Vector2f velocity;
    Vector2u windowSize;

public:
    Fireball(Vector2f position, Vector2f direction, float speed)
        : velocity(direction* speed)
    {
        shape.setRadius(10);
        shape.setFillColor(Color::Red);
        shape.setPosition(position);
    }


    void update(float deltaTime) {
        shape.move(velocity * deltaTime);
    }

    void draw(RenderWindow& window) const {
        window.draw(shape);
    }

    bool isOutOfBounds() const {
        Vector2f position = shape.getPosition();
        // checking if fireball is out of window
        return position.x < 0 || position.x > windowSize.x || position.y < 0 || position.y > windowSize.y;
    }
};
