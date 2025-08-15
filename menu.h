#pragma once

#include "game.h"
#include "SFML/Graphics.hpp"
#include <iostream>
#include <fstream>

using namespace sf;
using namespace std;

class Menu {
private:
    string playerName;
public:
    Sprite menu_bg;
    Texture menu_texture;
    Font a_font;

    Sprite n_bg;
    Texture n_texture;

    bool isPlayButtonPressed = false;
    bool isInstructionPressed = false;
    bool isHighscorePressed = false;

    string highScoreNames[3]; // store high score names
    int highScoreValues[3]; // store high score values

    Menu() {
        menu_texture.loadFromFile("External/img/st.jpg");
        menu_bg.setTexture(menu_texture);
        menu_bg.setScale(1.5, 2);
        a_font.loadFromFile("External/font/arial.ttf");

        n_texture.loadFromFile("External/img/nScreen.jpg");
        n_bg.setTexture(n_texture);
        n_bg.setScale(0.325, 0.375);
        playerName = getPlayerName();
    }

    void display_menu() {
        RenderWindow window(VideoMode(1200, 800), "Space shooter game");

        Text spaceInvader("Space Invaders", a_font, 75);
        Text playText("Play", a_font, 50);
        Text exitText("Exit", a_font, 50);
        Text instructionText("Instructions", a_font, 50);
        Text highscoresText("High Scores", a_font, 50);

        spaceInvader.setFillColor(Color(33, 02, 33));
        spaceInvader.setPosition(400, 150);

        playText.setFillColor(Color(30, 30, 70));
        playText.setPosition(550, 300);

        exitText.setFillColor(Color::White);
        exitText.setPosition(550, 520);

        instructionText.setFillColor(Color::White);
        instructionText.setPosition(490, 370);

        highscoresText.setFillColor(Color::White);
        highscoresText.setPosition(500, 450);

        Event e;

        int buttonSelected = 1; // buttons ranging from 1 - 3 (starting from 1 (Play) as default)
        while (window.isOpen()) {
            while (window.pollEvent(e)) {
                bool isPlaySelected = false;
                bool isExitSelected = false;
                bool isInstructionSelected = false;
                bool isHighscoreSelected = false;

                playText.setFillColor(Color::White);
                instructionText.setFillColor(Color::White);
                highscoresText.setFillColor(Color::White);
                exitText.setFillColor(Color::White);

                if (e.type == Event::Closed)
                    window.close();

                if (buttonSelected == 1) {
                    isPlaySelected = true;
                    playText.setFillColor(sf::Color(30, 30, 70));
                }
                else if (buttonSelected == 2) {
                    isInstructionSelected = true;
                    instructionText.setFillColor(Color(70, 0, 130));
                }
                else if (buttonSelected == 3) {
                    isHighscoreSelected = true;
                    highscoresText.setFillColor(Color(70, 0, 130));
                }
                else if (buttonSelected == 4) {
                    isExitSelected = true;
                    exitText.setFillColor(Color(70, 0, 130));
                }

                if (e.type == Event::KeyPressed) // don't remove this 
                {
                    if (Keyboard::isKeyPressed(Keyboard::Up) && buttonSelected > 1)
                        buttonSelected--;
                    else if (Keyboard::isKeyPressed(Keyboard::Down) && buttonSelected < 4)
                        buttonSelected++;

                    if (Keyboard::isKeyPressed(Keyboard::Enter)) {
                        if (buttonSelected == 1)
                            isPlayButtonPressed = true;
                        else if (buttonSelected == 2)
                            isInstructionPressed = true;
                        else if (buttonSelected == 3)
                            isHighscorePressed = true;
                        else if (buttonSelected == 4)
                            window.close();
                    }
                }

                window.clear(Color::Black);
                window.draw(menu_bg);

                window.draw(spaceInvader);
                window.draw(playText);
                window.draw(exitText);
                window.draw(highscoresText);
                window.draw(instructionText);

                window.display();

                if (isPlayButtonPressed) {
                    window.close();

                    Game g;
                    g.start_game();
                }

                if (isInstructionPressed) {
                    showInstructions(window);
                }

                if (isHighscorePressed) {
                    showHighScores(window);
                }
            }
        }
    }

    string getPlayerName() {
        RenderWindow window(VideoMode(1200, 800), "Enter Player Name");

        Font font;
        if (!font.loadFromFile("External/font/arial.ttf")) {
            cerr << "Failed to load font" << endl;
            return "";
        }

        Text inputText;
        inputText.setFont(font);
        inputText.setCharacterSize(40);
        inputText.setFillColor(Color::Green);
        inputText.setPosition(550, 200);
        inputText.setString("");

        Text nameT;
        nameT.setFont(font);
        nameT.setCharacterSize(40);
        nameT.setFillColor(Color::White);
        nameT.setPosition(450, 200);
        nameT.setString("Name: ");


        Text promptText;
        promptText.setFont(font);
        promptText.setCharacterSize(40);
        promptText.setFillColor(Color::White);
        promptText.setPosition(450, 100);
        promptText.setString("Enter your name traveller.. ");

        string playerName = "";
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode < 128) { // handles ASCII characters only
                        if (event.text.unicode == '\b') { // handle backspace
                            if (!playerName.empty()) {
                                playerName.pop_back();
                            }
                        }
                        else if (event.text.unicode == '\r') { // handle Enter key
                            ofstream outfile("currentplayer.txt");
                            if (outfile.is_open()) {
                                outfile << playerName;
                                outfile.close();
                            }
                            window.close(); 
                        }
                        else {
                            playerName += static_cast<char>(event.text.unicode);
                        }
                    }
                }
            }

            inputText.setString(playerName);

            window.clear();
            window.draw(n_bg);
            window.draw(promptText);
            window.draw(nameT);
            window.draw(inputText);
            window.display();
        }

        return playerName;
    }

    void showInstructions(RenderWindow& window) {
        Font font;
        if (!font.loadFromFile("External/font/arial.ttf")) {
            cerr << "Failed to load font" << endl;
        }
        else {
            Text instructionsText;
            instructionsText.setFont(font);
            instructionsText.setString("Press B to go back\n\n"
                "Objective:\n"
                "Defend your spaceship against waves of enemy Invaders and survive in order to beat the game.\n\n"
                "Controls:\n\n"
                "Arrow Keys: Move your spaceship in the corresponding direction (up, down, left, right).\n"
                "P: Pause the game.\n"
                "Esc (Escape): Quit the game.\n\n"
                "Gameplay:\n\n"
                "Movement:\n"
                "Use the arrow keys to navigate your spaceship through space.\n"
                "Dodge enemy bombs to avoid taking damage. You have only three lives.\"Shooting:\n"
                "Your spaceship automatically fires projectiles from its weapon.\n"
                "Focus on moving your spaceship while the weapon system automatically engages enemies.\n"
                "Keep an eye on your surroundings and adjust your positioning to optimize your firing angles.\n\n"
                "Enemies:\n\n"
                "- Encounter various types of enemy ships with different behaviors and attack patterns,\n"
                "like alpha, beta, and gamma invaders.\n"
                "- Encounter a monster that appears for 2 seconds and fires a lightning dodge.\n"
                "- Encounter a dragon that appears for 5 seconds and attacks in three different directions;\n"
                "dodge it.\n\n"
                "Power-ups:\n\n"
                "- Fire in all seven directions + spaceship unable to be destroyed.\n"
                "- Fire add-on feature (transformation of bullets into fire and destroying all\n"
                "the enemies in its way).\n"
                "- Danger add-on (dodge the danger sign).\n"
                "- Regenerate lives.\n");

            Sprite bg;
            Texture bgTexture;
            if (!bgTexture.loadFromFile("External/img/Ins.jpg")) {
                cerr << "Failed to load background image" << endl;
            }
            else {
                bg.setTexture(bgTexture);
                bg.setScale(1.5, 2);
            }

            instructionsText.setCharacterSize(18);
            instructionsText.setFillColor(Color::White);
            instructionsText.setPosition(20, 20);

            float textHeight = instructionsText.getGlobalBounds().height;
            float windowHeight = window.getSize().y;
            float posY = 20;

            while (window.isOpen() && isInstructionPressed) {
                Event event;
                while (window.pollEvent(event)) {
                    if (event.type == Event::Closed || event.type == Event::KeyPressed) {
                        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                            window.close();
                        }
                        else if (Keyboard::isKeyPressed(Keyboard::B)) {
                            isInstructionPressed = false;
                        }
                    }
                }

                if (Keyboard::isKeyPressed(Keyboard::Up)) {
                    if (posY < 20)
                        posY += 10; // Adjust the scrolling speed
                }
                if (Keyboard::isKeyPressed(Keyboard::Down)) {
                    if (posY > windowHeight - textHeight - 20)
                        posY -= 10; // Adjust the scrolling speed
                }

                instructionsText.setPosition(20, posY);

                window.clear();
                window.draw(bg);
                window.draw(instructionsText);
                window.display();
            }
        }
    }

    void showHighScores(RenderWindow& window) {
        Font font;
        if (!font.loadFromFile("External/font/arial1.ttf")) {
            cerr << "Failed to load font" << endl;
        }
        else {
            Text highScoreTitle("High Scores", font, 50);
            highScoreTitle.setFillColor(Color::White);
            highScoreTitle.setPosition(500, 100);

            Sprite bg;
            Texture bgTexture;
            if (!bgTexture.loadFromFile("External/img/Ins.jpg")) {
                cerr << "Failed to load background image" << endl;
            }
            else {
                bg.setTexture(bgTexture);
                bg.setScale(1.5, 2);
            }

            float windowHeight = window.getSize().y;
            float posY = 150;

            while (window.isOpen() && isHighscorePressed) {
                Event event;
                while (window.pollEvent(event)) {
                    if (event.type == Event::Closed || event.type == Event::KeyPressed) {
                        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                            window.close();
                        }
                        else if (event.type == Event::Closed) {
                            window.close();
                        }
                        else if (Keyboard::isKeyPressed(Keyboard::B)) {
                            isHighscorePressed = false;
                        }
                    }
                }

                window.clear();
                window.draw(bg); // change highscore background here
                window.draw(highScoreTitle);

                for (int i = 0; i < 3; ++i) {
                    loadHighScores();
                    Text scoreText("Top " + to_string(i + 1) + " : \t\t" + highScoreNames[i] + ": " + to_string(highScoreValues[i]), font, 30);
                    scoreText.setFillColor(Color::White);
                    scoreText.setPosition(450, posY + 40 + i * 80); // Adjust position as needed
                    window.draw(scoreText);
                }

                window.display();
            }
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
            // if theres no highscore (first play through) it adds default value
            for (int i = 0; i < 3; ++i) {
                highScoreNames[i] = "AAA";
                highScoreValues[i] = 0;
            }
        }
    }
};

