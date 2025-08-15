#pragma once
#include "Enemy.h"
#include "Bomb.h"
#include <cstdlib>
#include <ctime>

class Invader : public Enemy {
protected:
    Clock bombClock;
    float bombInterval;
    float initialDelay;
    vector<Bomb> bombs;
    Texture bombTexture;

public:
    Invader(const string& texturePath, const string& bombTexturePath, float startX, float startY, float speed, int level, float bombInterval)
        : Enemy(texturePath, startX, startY, speed, level), bombInterval(bombInterval) {
        if (!bombTexture.loadFromFile(bombTexturePath)) {
            cerr << "Failed to load bomb texture" << endl;
        }
        sprite.setScale(0.75f, 0.75f);

        // adding delay for randomization of bomb dropping

        srand(static_cast<unsigned int>(time(0)));

        initialDelay = static_cast<float>(rand() % 2000 + 1000) / 1000.0f;
    }

    virtual void dropBomb() {
        float elapsedTime = bombClock.getElapsedTime().asSeconds();
        if (elapsedTime >= initialDelay && (elapsedTime - initialDelay) >= bombInterval) {
            bombs.push_back(Bomb(position.x, position.y, "External/img/PNG/Effects/fire01.png"));
            bombClock.restart();
            initialDelay = 0; // Reset initial delay to 0 after the first bomb drop
        }
    }

    void updateBombs(RenderWindow& window, Player& player) {
        for (auto it = bombs.begin(); it != bombs.end();) {
            it->move();
            it->draw(window);
            if (it->isOutOfBounds(window.getSize().y)) {
                it = bombs.erase(it);
            }
            else {
                if (it->checkCollision(player)) {
                    player.decreaseLives();
                    it = bombs.erase(it);
                }
                else {
                    ++it;
                }
            }
        }
    }

    virtual int getScore() override = 0;

    void destroy() {
        setAlive(false);
    }

    void update(float deltaTime) {
        position.x += speed * deltaTime * 40; // moving horizontally
        sprite.setPosition(position);
    }

    void update(float deltaTime, float windowWidth) {
        position.x += speed * deltaTime * 40; // same as above but with 2 parameters
        sprite.setPosition(position);

        if (position.x <= 0 || position.x + sprite.getGlobalBounds().width >= windowWidth) {
            speed = -speed; // change direction
        }
    }

};
