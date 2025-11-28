// Module 1+2: Game (Window + Loop) + Player
#pragma once

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Paddle.h"
#include "Ball.h"
#include "Combo.h"

class Game {
public:
	Game();
	void run();
	Player& getGirl() { return girl; }
	Paddle& getAiPaddle() { return aiPaddle; }
	Ball& getBall() { return foodBall; }
	int getPlayerScore() const { return playerScore; }
	int getAiScore() const { return aiScore; }

private:
	sf::RenderWindow window; // 800x600 pink café window
	Player girl;             // left-side player
	Paddle aiPaddle;         // right-side AI paddle
	Ball foodBall;           // yellow ball
	Combo combo;             // rally combo tracker

	int playerScore = 0;
	int aiScore = 0;
	bool gameOver = false;

	sf::Font hudFont;
	sf::Text scoreText;
	sf::Text resultText;

	float girlInputVelY = 0.f; // last frame's player vertical velocity
	float girlSwingTimer = 0.f;
	bool girlSwingQueued = false;
	bool lastHitFrame = false;

	// Background
	sf::Texture bgTexture;
	sf::Sprite bgSprite;

	void handleInput(float dt);
	void update(float dt);
	void render();
	void resetMatch();
	void updateScoreboard();
	void onPoint(bool playerScored);
};

