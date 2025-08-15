#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Bullet.h"
#include <vector>
#include <iostream>

using namespace sf;
using namespace std;

const float PI = 3.14159265;

class Player {
private:
    float speed = 0.1;
    int x, y;
    bool invincible = false;
    bool multiDirectionFire = false;
    bool bulletsOnFire = false;
    int lives = 3;
    float bulletSpeed = 1.0f;
    float DefaultSpeed = 1.5f;
    Clock invincibleClock;
    string effect;

public:
    Texture tex;
    Sprite sprite;
    Clock clock;

    Player(string png_path) 
    {
        tex.loadFromFile(png_path);
        sprite.setTexture(tex);
        x = 500; y = 650;
        sprite.setPosition(x, y);
        sprite.setScale(0.75f, 0.75f);
        effect = "none";
    }
    string getType() { return effect; }
    void setType(string x) { effect = x; }
    void move(std::string s) {
        float delta_x = 0, delta_y = 0;
        if (s == "w")
            delta_y = -8;
        else if (s == "s")
            delta_y = 8;
        else if (s == "a")
            delta_x = -8;
        else if (s == "d")
            delta_x = 8;

        delta_x *= speed;
        delta_y *= speed;

        sprite.move(delta_x, delta_y);
    }
    void fireBullet(vector<Bullet>& bullets) const {
        if (multiDirectionFire) {
            // fire bullets in multiple directions
            for (int i = 0; i < 8; ++i) {
                float angle = i * (2 * PI / 8); // calculate angle for each bullet
                float deltaX = cos(angle) * bulletSpeed; // calculate x component of velocity
                float deltaY = sin(angle) * bulletSpeed; // calculate y component of velocity
                bullets.emplace_back(sprite.getPosition().x, sprite.getPosition().y, deltaX, deltaY); // Add bullet to vector
            }
        }
        else if (bulletsOnFire) {
            // fire bullets with fire effect
            for (int i = 0; i < 10; ++i) {
                float angle = i * (2 * PI / 10); // calculate angle for each bullet
                float deltaX = cos(angle) * bulletSpeed; // calculate x component of velocity
                float deltaY = sin(angle) * bulletSpeed; // calculate y component of velocity
                bullets.emplace_back(sprite.getPosition().x, sprite.getPosition().y, deltaX, deltaY); // Add bullet to vector
            }
        }
        else 
        {
            // fire single bullet
            bullets.emplace_back(sprite.getPosition().x + 70, sprite.getPosition().y, 0, -DefaultSpeed); // Add bullet object to vector
        }
 
    }
    int getLives() const 
    {
        return lives;
    }
        
    void updateBullets(RenderWindow& window, vector<Bullet>& bullets, vector<Enemy*>& enemies) {
        if (clock.getElapsedTime().asSeconds() >= 0.5) {
            fireBullet(bullets);
            clock.restart();
        }

        for (auto& bullet : bullets) {
            bullet.move();
            bullet.draw(window);
        
        }
    }

    FloatRect getGlobalBounds() const {
        return sprite.getGlobalBounds();
    }


    void setInvincible(bool value)
    {
        invincible = value;
        invincibleClock.restart(); // restart the invincibility clock
        cout << "Invincible: " << (invincible ? "Enabled" : "Disabled") << endl;
    }

    bool isInvincible() const {
        return invincible;
    }

    void enableMultiDirectionFire() {
        multiDirectionFire = true;
        invincible = true;
        invincibleClock.restart();
        //cout << "Multi-Directional Fire: Enabled" << endl;
    }
    float getTime() { return invincibleClock.getElapsedTime().asSeconds(); }

    void disableMultiDirectionFire() {
        multiDirectionFire = false;
        invincible = false;
        //cout << "Multi-Directional Fire: Disabled" << endl;
    }

    void setBulletsOnFire(bool value) {
        bulletsOnFire = value;
        cout << "Bullets on Fire: " << (bulletsOnFire ? "Enabled" : "Disabled") << endl;
    }

    void decreaseLives() {
        if (!invincible && invincibleClock.getElapsedTime().asSeconds() > 5.0f) {
            lives--; 
            cout << "Lives: " << lives << endl;
        }
    }

    void decreaseLives(int amount) {
        if (!invincible && invincibleClock.getElapsedTime().asSeconds() > 5.0f) {
            lives -= amount; // decrease player lives only if not invincible or invincibility has expired
            cout << "Lives: " << lives << endl;
        }
    }

    void increaseLives(int amount) {
        lives += amount;
        cout << "Lives: " << lives << endl;
    }
    Vector2f getPosition() const {
        return sprite.getPosition();
    }
};
