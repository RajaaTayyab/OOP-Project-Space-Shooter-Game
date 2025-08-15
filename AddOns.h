#pragma once

#include <SFML/Graphics.hpp> 
#include "spaceship.h"

class AddOns {
protected:
    Vector2f position;
    Vector2f speed;
    Sprite sprite;
    Texture texture;
    bool exists;
    string type;

public:
    AddOns(const std::string& textureFile, const Vector2f& initialSpeed) {
        exists = true;
        if (!texture.loadFromFile(textureFile)) {
            std::cerr << "Failed to load texture from file: " << textureFile << std::endl;
        }
        sprite.setTexture(texture);
        position = Vector2f(rand() % 1200, -50); 
        speed = initialSpeed;
        sprite.setPosition(position);
        type = "null";
    }
    virtual void setEffect(bool e) {}
    virtual bool getEffect() { cout << "here" << endl; return true; }
    virtual void ApplyEffect(Player*& player) { }//cout << "stuck" << endl; }
    virtual void updateEffect(Player*& player) = 0;

    void update(float deltaTime) {
        position += speed * deltaTime;
        sprite.setPosition(position);
    }

    void draw(RenderWindow& window) {
       if (exists)
            window.draw(sprite);
    }
    void setExists(bool v) { exists = v; }
    bool getExists() { return exists; }
    virtual ~AddOns() {}

    virtual FloatRect getGlobalBounds() const {
        return sprite.getGlobalBounds();
    }
    virtual string getType() { return this->type; }

    void setPosition(const Vector2f& pos) {
        sprite.setPosition(pos);
    }
};
