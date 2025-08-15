#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <iostream>
#include <vector>
#include "spaceship.h"
#include "AlphaInvader.h"
#include "BetaInvader.h"
#include "GammaInvader.h"
#include "Enemy.h"
#include "monster.h"
#include "dragon.h"
#include "AddOns.h"
#include "PowerUp.h"
#include "Fire.h"
#include "Danger.h"
#include "Lives.h"
#include "fstream"

using namespace sf;
using namespace std;

const char title[] = "OOP-Project, Spring-2024";

class Game
{
private:
    Sprite background;
    Texture bg_texture;
    Player* p;
    vector<Bullet> bullets;
    vector<Enemy*> enemies;
    //vector<AddOns*> addons;
    AddOns* addons;
    bool isPaused;
    bool gameOver;
    int score;
    int level;
    int lives;
    int enemyKilled;
    Font font;
    Font font1;
    Text scoreText;
    Text livesText;
    Text levelText;
    Texture pauseTexture;
    Sprite pauseBackground;
    Texture gameOverTexture;
    Sprite gameOverBackground;
    Text pausedText;
    Text unpauseText;
    Text exitText;
    Clock phaseTimer;
    SoundBuffer buffer;
    Sound sound;
    Clock gameClock;
    bool pen;
    Clock penClock;


    // Game Over screen texts
    Text gameOverText;
    Text replayText;
    Text exitGameOverText;
    Text hpText;

    int phaseNumber;

    bool monsterSpawned;

    string playerName;

    string highScoreNames[3];
    int highScoreValues[3];

    Clock dragonClock;
    bool dragonShouldAppear;

  
public:
    Game() : isPaused(false), gameOver(false), score(0), level(0), lives(3), 
        monsterSpawned(false), enemyKilled(68), phaseNumber(1), dragonShouldAppear()
    {
        p = new Player("External/img/shipMain.png");
        bg_texture.loadFromFile("External/img/Bg.jpg");
        background.setTexture(bg_texture);
        background.setScale(1.75f, 2.0f);
        pen = false;
        buffer.loadFromFile("External/music/we.mp3");
        sound.setBuffer(buffer);
        sound.setVolume(50);
        sound.play();

        srand(static_cast<unsigned int>(time(0)));
        int r = rand() % 4;
        cout << r << endl;
        if (r == 0)
            addons = new PowerUp(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
        else if (r == 1)
            addons = new Fire(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
        else if (r == 2)
            addons = new Danger(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
        else if (r == 3)
            addons = new Lives(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
        gameClock.restart();
        bool err = true;
 
        loadHighScores();

        readCurrentPlayerName();

        if (!font.loadFromFile("External/font/arial1.ttf")) {
            cerr << "Failed to load font" << endl;
        }

        scoreText.setFont(font);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(Color::White);
        scoreText.setPosition(10, 10);

        livesText.setFont(font);
        livesText.setCharacterSize(24);
        livesText.setFillColor(Color::White);
        livesText.setPosition(10, 40);

        levelText.setFont(font);
        levelText.setCharacterSize(24);
        levelText.setFillColor(Color::White);
        levelText.setPosition(10, 70);

        pauseTexture.loadFromFile("External/img/Pause.jpg");
        pauseBackground.setTexture(pauseTexture);
        pauseBackground.setScale(1.5f, 2.0f);

        gameOverTexture.loadFromFile("External/img/Ins.jpg");
        gameOverBackground.setTexture(gameOverTexture);
        gameOverBackground.setScale(1.5f, 2.0f);

        pausedText.setFont(font);
        pausedText.setCharacterSize(60);
        pausedText.setFillColor(Color::White);
        pausedText.setPosition(450, 300);
        pausedText.setString("Game Paused");

        unpauseText.setFont(font);
        unpauseText.setCharacterSize(30);
        unpauseText.setFillColor(Color::White);
        unpauseText.setPosition(440, 425);
        unpauseText.setString("Press P to resume the game");

        exitText.setFont(font);
        exitText.setCharacterSize(30);
        exitText.setFillColor(Color::White);
        exitText.setPosition(440, 500);
        exitText.setString("Press Esc to exit the game");

        font.loadFromFile("External/font/arial1.ttf");
        gameOverText.setFont(font);
        gameOverText.setCharacterSize(80);
        gameOverText.setFillColor(Color::Blue);
        gameOverText.setPosition(450, 275);
        gameOverText.setString("Game Over");

        replayText.setFont(font);
        replayText.setCharacterSize(30);
        replayText.setFillColor(Color::White);
        replayText.setPosition(440, 425);
        replayText.setString("Press R to replay the game");

        hpText.setFont(font);
        hpText.setCharacterSize(24);
        hpText.setFillColor(Color::Black);
        hpText.setPosition(550, 10);
        hpText.setString("Monster");

    }

    ~Game() {
        delete p;
        p = nullptr;

        for (auto enemy : enemies) 
        {
            delete enemy;
        }

        bullets.clear();
        enemies.clear();
        bullets.clear();

        gameOver = false;
        sound.stop();
        return;
    }


    void adjustPlayerPosition(Player* p, const Vector2u& windowSize) {
        Vector2f position = p->sprite.getPosition();
        float playerWidth = p->sprite.getGlobalBounds().width;
        float playerHeight = p->sprite.getGlobalBounds().height;

        // Horizontal movement
        if (position.x < -playerWidth)
            position.x = windowSize.x;
        else if (position.x > windowSize.x)
            position.x = -playerWidth;

        // Vertical movement
        if (position.y < -playerHeight)
            position.y = windowSize.y;
        else if (position.y > windowSize.y)
            position.y = -playerHeight;

        p->sprite.setPosition(position);
    }

    void checkCollisionWithPlayer() {
        for (int i = 0; i < 1; i++)
        {
            if (addons->getGlobalBounds().intersects(p->getGlobalBounds()) && addons->getExists())
            {
                addons->setExists(false);
                addons->ApplyEffect(p);
                if (addons->getType()=="powerup")
                    p->enableMultiDirectionFire();
                else if (addons->getType() == "fire"){
                    pen = true;
                    penClock.restart();
                }
            }
        }
      
    }

    void checkCollisionWithShip(Player* player, vector<Enemy*>& enemies)
    {
        for (auto& enemy : enemies)
        {
            if (p->getGlobalBounds().intersects(enemy->getBounds()))
            {
               if (lives > 0)
                    p->decreaseLives(5);

                
            }
        }
    }

    void updateScore(int value) {
        score += value;
    }

    void start_game() 
    {
        
        srand(static_cast<unsigned int>(time(0)));
        RenderWindow window(VideoMode(1200, 800), title);
        Clock clock;
        Clock clock1;
        Clock invincibleClock;

        bool invincible = false;

        while (window.isOpen())
        {
            float time = clock.restart().asSeconds();
            Time deltaTime = clock1.restart();

            Event e;
            while (window.pollEvent(e)) 
            {
                if (e.type == Event::Closed)
                    window.close();

                if (e.type == Event::KeyPressed && e.key.code == Keyboard::P) {
                    isPaused = !isPaused;
                }
            }
            

            if (!isPaused)
            {

                if (Keyboard::isKeyPressed(Keyboard::Left))
                    p->move("a");
                if (Keyboard::isKeyPressed(Keyboard::Right))
                    p->move("d");
                if (Keyboard::isKeyPressed(Keyboard::Up))
                    p->move("w");
                if (Keyboard::isKeyPressed(Keyboard::Down))
                    p->move("s");

                adjustPlayerPosition(p, window.getSize());
                p->updateBullets(window, bullets, enemies);

                if (!addons->getExists() && gameClock.getElapsedTime().asSeconds() >= 5)
                {
                    int r = rand() % 4;
                    if (r == 0)
                        addons = new PowerUp(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
                    else if (r == 1)
                        addons = new Fire(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
                    else if (r == 2)
                        addons = new Danger(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
                    else if (r == 3)
                        addons = new Lives(Vector2f(rand() % 1200, 0), Vector2f(0, 75));
                    gameClock.restart();
                }

                checkCollisionWithPlayer();
                if (lives >= 0)
                    checkCollisionWithShip(p, enemies);

                if (p->getTime() >= 5 && addons->getExists())//&& p->getType() == "powerup")
                {
                    p->disableMultiDirectionFire();
                    addons->setEffect(false);
                    //addons->setExists()
                    gameClock.restart();
                    p->setType("none");
                }
                if (penClock.getElapsedTime().asSeconds() >= 5 && pen)
                {

                    pen = false;
                }
                for (auto it = bullets.begin(); it != bullets.end();) {
                    bool bulletErased = false;
                    for (auto itEnemy = enemies.begin(); itEnemy != enemies.end();) {
                        if (it->checkCollision(**itEnemy)) {
                            // Decrease enemy's health points when hit by a bullet
                            (*itEnemy)->hitByBullet();

                            // Check if the enemy is still alive
                            if (!(*itEnemy)->isAlive()) {
                                // If enemy is dead, mark it as killed and delete it later
                                updateScore((*itEnemy)->getScore());
                                delete* itEnemy;
                                if (!pen) {
                                    itEnemy = enemies.erase(itEnemy);
                                    enemyKilled++;
                                }
                            }
                            it = bullets.erase(it);
                            bulletErased = true;
                            break;
                        }
                        else {
                            ++itEnemy;
                        }
                    }
                    if (!bulletErased)
                    {
                        ++it;
                    }
                }

                addons->update(time);

                if (enemyKilled == 69)
                    monsterSpawned = false;

                if (!monsterSpawned)
                {
                    if (enemyKilled == 68)
                    {
                        float startX = 300;
                        float startY = 150;
                        cout << "\nmonster spawn\n";
                        // create a new instance of Monster
                        Monster* monster = new Monster(startX + 100, startY - 100, 30.0f, 2, *p);
                        enemies.push_back(monster);
                        monsterSpawned = true;
                    }
                }



                if (enemyKilled == 0)
                {
                    if (phaseNumber == 1)
                    {
                        level1phase1();
                        level++;
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 16)
                {
                    if (phaseNumber == 2)
                    {
                        level1phase2();
                        phaseNumber++;
                    }
                } 
                else if (enemyKilled == 28)
                {
                    if (phaseNumber == 3) {
                        level1phase3();
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 38 )
                {
                    if (phaseNumber == 4) {
                        level2phase1();
                        addons->setExists(false);
                        level++;
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 50)
                {
                    if (phaseNumber == 5) {
                        level2phase2();
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 58)
                {
                    if (phaseNumber == 6) {
                        level2phase3();
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 69) // +1 ( of monster's count)
                {
                    if (phaseNumber == 7) {
                        level3phase1();
                        addons->setExists(false);
                        level++;
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 93)
                {
                    if (phaseNumber == 8) {
                        level3phase2();
                        phaseNumber++;
                    }
                }
                else if (enemyKilled == 106)
                {
                    if (phaseNumber == 9) {
                        level3phase3();
                        phaseNumber++;
                    }
                }
            }

            window.clear(Color::Black);
            window.draw(background);
            window.draw(p->sprite);

            for (auto& bullet : bullets) {
                bullet.draw(window);
            }

            // Update enemies
            for (auto& enemy : enemies) {
                enemy->draw(window);
                if (auto invader = dynamic_cast<Invader*>(enemy)) {
                    invader->updateBombs(window, *p);
                    invader->update(deltaTime.asSeconds(), window.getSize().x);
                    invader->dropBomb();
                }
                if (auto monster = dynamic_cast<Monster*>(enemy)) {
                    monster->update(deltaTime);
                }
                if (auto dragon = dynamic_cast<Dragon*>(enemy)) {
                    dragon->update(deltaTime);
                }
            }

            for (auto& enemy : enemies) {
                if (auto monster = dynamic_cast<Monster*>(enemy)) {
                    if (p->getGlobalBounds().intersects(monster->getLightningBeam().getGlobalBounds())) {
                        // Player collided with the monster's lightning beam, decrement player lives by 1
                        if (!invincible && invincibleClock.getElapsedTime().asSeconds() > 5.0f) {
                            if (lives > 0)
                                p->decreaseLives();
                        }
                    }
                }
            }

            addons->draw(window);

            scoreText.setString("Score: " + to_string(score));
            window.draw(scoreText);
            livesText.setString("Lives: " + to_string(p->getLives()));
            window.draw(livesText);
            levelText.setString("Level: " + to_string(level));
            window.draw(levelText);
            if (monsterSpawned)
                window.draw(hpText);


            lives = p->getLives();
            if (lives <= 0)
                gameOver = true;

            if (isPaused) 
            {
                window.draw(pauseBackground);
                window.draw(pausedText);
                window.draw(unpauseText);
                window.draw(exitText);

                if (Keyboard::isKeyPressed(Keyboard::Escape))
                    window.close();
            }

            if (gameOver) {
                window.clear();
                window.draw(gameOverBackground);
                window.draw(gameOverText);
                window.draw(replayText);
                window.draw(exitText);
                
                updateHighScores();

                if (Keyboard::isKeyPressed(Keyboard::Escape))
                    window.close();

                if (Keyboard::isKeyPressed(Keyboard::R))
                {
                    window.close();
                    sound.stop();

                    Game newGame;
                    newGame.start_game();

                    return;
                }
            }

            window.display();
        }
    }

    void readCurrentPlayerName() {
        ifstream file("currentplayer.txt");
        if (file.is_open()) {
            getline(file, playerName);
            file.close();
        }
        else {
            cout << "Unable to open file 'currentplayer.txt'.";
        }
    }

    void loadHighScores() {
        ifstream infile("highscores.txt");
        if (infile.is_open()) {
            for (int i = 0; i < 3; ++i) {
                infile >> highScoreNames[i] >> highScoreValues[i];
            }
            infile.close();
        }
        else {
            for (int i = 0; i < 3; ++i) {
                highScoreNames[i] = "AAA";
                highScoreValues[i] = 0;
            }
        }
    }

    void saveHighScores() {
        ofstream outfile("highscores.txt");
        for (int i = 0; i < 3; ++i) {
            outfile << highScoreNames[i] << " " << highScoreValues[i] << endl;
        }
        outfile.close();
    }

    void updateHighScores() {
        bool updated = false; // flag to track if score has been updated
        for (int i = 0; i < 3; ++i) {
            if (score > highScoreValues[i]) {
                // shift lower scores down
                for (int j = 2; j > i; --j) {
                    highScoreNames[j] = highScoreNames[j - 1];
                    highScoreValues[j] = highScoreValues[j - 1];
                }

                
                if (highScoreNames[0] == playerName)
                    break;
                else if (highScoreNames[1] == playerName)
                    break;
                else if (highScoreNames[2] == playerName)
                    break;

                // Insert new high score
                highScoreNames[i] = playerName;
                highScoreValues[i] = score;
                updated = true; 
                break; 
            }
        }
        if (updated) {
            saveHighScores();
        }
    }

    void displayHighScores() {
        cout << "High Scores:" << endl;
        for (int i = 0; i < 3; ++i) {
            cout << highScoreNames[i] << ": " << highScoreValues[i] << endl;
        }
    }


    // rectangle
    void level1phase1() {    
        const int numRows = 4;
        const int numCols = 6;
        const float startX = 250;
        const float startY = 100;
        const float spacingX = 120;
        const float spacingY = 80;

        // Loop to create the top and bottom rows
        for (int col = 0; col < numCols; ++col) {
            float xTop = startX + col * spacingX;
            float yTop = startY;
            float xBottom = startX + col * spacingX;
            float yBottom = startY + (numRows - 1) * spacingY;
            enemies.push_back(new AlphaInvader(xTop, yTop, 1, 5.0f));
            enemies.push_back(new AlphaInvader(xBottom, yBottom, 1, 5.0f));
        }

        // Loop to create the left and right columns (excluding corners)
        for (int row = 1; row < numRows - 1; ++row) {
            float xLeft = startX;
            float yLeft = startY + row * spacingY;
            float xRight = startX + (numCols - 1) * spacingX;
            float yRight = startY + row * spacingY;
            enemies.push_back(new AlphaInvader(xLeft, yLeft, 1, 5.0f));
            enemies.push_back(new AlphaInvader(xRight, yRight, 1, 5.0f));
        }
    }

    // triangle
    void level1phase2() {
        const int numRows = 5;
        const float startX = 350;
        const float startY = 400; 
        const float spacingX = 100;
        const float spacingY = 80;

        // Loop to create the outline of the pyramid
        for (int row = numRows - 1; row >= 0; --row) { // Reversed loop
            int numCols = numRows - row;
            float rowStartX = startX + row * (spacingX / 2); 

            // Create invaders only at the edges of the pyramid
            if (row == 0 || row == numRows - 1) {
                for (int col = 0; col < numCols; ++col) {
                    float x = rowStartX + col * spacingX;
                    float y = startY - row * spacingY; // Adjusted y position to decrease as row increases
                    enemies.push_back(new BetaInvader(x, y, 1, 3.0f));
                }
            }
            else {
                // create invaders only at the first and last positions of each row
                float x1 = rowStartX;
                float y1 = startY - row * spacingY;
                float x2 = rowStartX + (numCols - 1) * spacingX;
                float y2 = y1;
                enemies.push_back(new BetaInvader(x1, y1, 1, 3.0f));
                enemies.push_back(new BetaInvader(x2, y2, 1, 3.0f));
            }
        }
    }

    // cross
    void level1phase3() {
        const int numCols = 5;
        const int numRows = 5;
        const float startX = 350;
        const float startY = 80;
        const float spacingX = 70;
        const float spacingY = 80;

        // Create the diagonal lines of the cross
        for (int i = 0; i < numRows; ++i) {
            enemies.push_back(new GammaInvader(startX + i * spacingX, startY + i * spacingY, 1, 2.0f)); // From top-left to bottom-right
            enemies.push_back(new GammaInvader(startX + i * spacingX, startY - i * spacingY + (numRows - 1) * spacingY, 1, 2.0f)); // From top-right to bottom-left
        }
    }

    // circle
    void level2phase1() {
        const int numInvaders = 12; 
        const float centerX = 500; 
        const float centerY = 250;
        const float radius = 200; // Radius of the circle
        const float angleIncrement = 360.0f / numInvaders; // Angle between each invader

        for (int i = 0; i < numInvaders; ++i) {
            // Calculate the angle for this invader
            float angle = i * angleIncrement;
            float radianAngle = angle * (3.14159265358979323846 / 180.0f);
            // Calculate the position of the invader on the circle
            float x = centerX + radius * cos(radianAngle);
            float y = centerY + radius * sin(radianAngle);
            // Create the invader at the calculated position
            AlphaInvader* invader = new AlphaInvader(x, y, 2, 5.0f);
            enemies.push_back(invader);
        }
    }

    // diamond
    void level2phase2() {
        const int numRows = 5; // rows for each pyramid
        const float startX = 600; 
        const float startY = 220; 
        const float spacingY = 95; 
        const int maxCols = 5;

        // Create the upper part of the diamond (pointing up)
        for (int row = 1; row < numRows; ++row) {
            int numCols = maxCols - row * 2; // Number of columns decreases as row increases
            float rowStartX = startX - (numCols - 1) * spacingY / 2; 
            for (int col = 0; col < numCols; ++col) {
                float x = rowStartX + col * spacingY;
                float y = startY - row * spacingY; 

                // Check if the invader position is in the inner part of the diamond
                if (row != 0 && row != numRows - 1 && col != 0 && col != numCols - 1) {
                    // Skip creating invaders for the inner part
                    continue;
                }



                BetaInvader* invader = new BetaInvader(x, y, 2, 2.0f);
                enemies.push_back(invader);
            }
        }

        // Create the lower part of the diamond (pointing down)
        for (int row = 0; row < numRows; ++row) {
            int numCols = maxCols - (numRows - 1 - row) * 2; 
            float rowStartX = startX - (numCols - 1) * spacingY / 2; 
            for (int col = 0; col < numCols; ++col) {
                float x = rowStartX + col * spacingY;
                float y = startY + (numRows - 1) * spacingY - row * spacingY; 

                // Check if the invader position is in the inner part of the diamond
                if (row != 0 && row != numRows - 1 && col != 0 && col != numCols - 1) {
                    // Skip creating invaders for the inner part
                    continue;
                }
                if (row == 4)
                    if (col == 1 || col == 2 || col == 3)
                        continue;

                BetaInvader* invader = new BetaInvader(x, y, 2, 2.0f);
                enemies.push_back(invader);
            }
        }
    }
    
    // heart
    void level2phase3() {
        const int numRows = 11;
        const float startX = 500; 
        const float startY = 250; 
        const float spacingY = 50; 
        const float spacingX = 100; 
        const int maxCols = 16; 

        const char heartShape[numRows][maxCols] = 
        {
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', '*', ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
            { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' }
        };

        float heartStartX = startX - (maxCols - 1) * spacingX / 2;
        float heartStartY = startY - (numRows - 1) * spacingY / 2;

        for (int row = 0; row < numRows; ++row) {
            for (int col = 0; col < maxCols; ++col) {
                if (heartShape[row][col] == '*') {
                    float x = heartStartX + col * spacingX;
                    float y = heartStartY + row * spacingY;
                    GammaInvader* invader = new GammaInvader(x, y, 2, 2.0f);
                    enemies.push_back(invader);
                }
            }
        }
    }

    // filled rectangle
    void level3phase1() 
    {
        const int numRows = 4;
        const int numCols = 6;
        const float startX = 250;
        const float startY = 100;
        const float spacingX = 120;
        const float spacingY = 80;

        // Loop to create the entire rectangle
        for (int row = 0; row < numRows; ++row) {
            for (int col = 0; col < numCols; ++col) {
                float x = startX + col * spacingX;
                float y = startY + row * spacingY;
                enemies.push_back(new AlphaInvader(x, y, 1, 5.0f));
            }
        }
    }

    // filled diamond
    void level3phase2() 
    {
        const int numRows = 5; 
        const float startX = 600; 
        const float startY = 250;
        const float spacingY = 100;
        const int maxCols = 5; 

        // Create the upper part of the diamond (pointing up)
        for (int row = 1; row < numRows; ++row) 
        {
            int numCols = maxCols - row * 2; 
            float rowStartX = startX - (numCols - 1) * spacingY / 2; 
            for (int col = 0; col < numCols; ++col) {
                float x = rowStartX + col * spacingY;
                float y = startY - row * spacingY; 
                BetaInvader* invader = new BetaInvader(x, y, 2, 2.0f);
                enemies.push_back(invader);
            }
        }

        // Create the lower part of the diamond (pointing down)
        for (int row = 0; row < numRows; ++row) 
        {
            int numCols = maxCols - (numRows - 1 - row) * 2; 
            float rowStartX = startX - (numCols - 1) * spacingY / 2; 
            for (int col = 0; col < numCols; ++col) {
                float x = rowStartX + col * spacingY;
                float y = startY + (numRows - 1) * spacingY - row * spacingY; 

                BetaInvader* invader = new BetaInvader(x, y, 2, 2.0f);
                enemies.push_back(invader);
            }
        }
    }

    // filled triangle
    void level3phase3() 
    {
        const int numRows = 7;
        const float startX = 275;
        const float startY = 350; 
        const float spacingX = 120; 
        const float spacingY = 80; 

        // Loop to create the filled triangle
        for (int row = numRows - 1; row >= 0; --row) { // Reversed loop
            int numCols = numRows - row; // Number of columns increases as row decreases
            float rowStartX = startX + row * (spacingX / 2); 

            // Create invaders between the edges of the triangle
            for (int col = 1; col < numCols - 1; ++col)
            {
                float x = rowStartX + col * spacingX;
                float y = startY - row * spacingY; 
                enemies.push_back(new BetaInvader(x, y, 1, 3.0f));
            }
        }
    }

};
