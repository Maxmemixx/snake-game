#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include "GameState.h"
#include "GameObject.h"
#include "Snake.h"
#include "Food.h"
#include "Button.h"

/*
* Class that takes care of all of the events in the game.
*/
class GameController
{
private:
	GameState gameState;
	std::vector<GameObject*> gameObjects;
	std::unique_ptr<Snake> snake;
	std::unique_ptr<Food> food;
	std::unique_ptr<Button> playButton;
	std::unique_ptr<Button> quitButton;
	std::unique_ptr<Button> playAgainButton;
	sf::RenderWindow window;
	sf::Text pauseText;
	sf::Text titleText;
	sf::Text highscoreText;
	sf::Text gameOverText;
	sf::Text scoreText;
	sf::Font font;
	bool paused;
	int windowWidth;
	int windowHeight;
	int score;
	int highscore;

public:
	GameController();
	~GameController();
	void initialize();
	bool running() const;
	void processEvents();
	void update();
	void render();
	void run();
	void pause();
	bool isSnakeOutsideWindow(const Snake& snake) const;
	bool isSnakeCollidingWithFood(const Snake& snake, const Food& food) const;
	void checkCollision();
	void updateScore();
	void updateHighscore();
	bool newHighscore();
	void gameOver();
};

#endif
