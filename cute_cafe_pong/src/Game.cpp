// Module 1+2: Game (Window + Loop) + Player
#include "Game.h"

#include <algorithm>
#include <string>

namespace {
constexpr float kBaseBallSpeed = 300.f;
constexpr float kMaxBallSpeed = 520.f;
}

Game::Game()
	: window(sf::VideoMode(800, 600), "Cute Café Pong 💕")
{
	window.setFramerateLimit(60);

	// Load background image (supports several base paths)
	auto tryLoadBG = [&](const std::string& filename) {
		static const char* bases[] = {
			"assets/",
			"assets/sprites/",
			"../assets/",
			"../assets/sprites/",
			"cute_cafe_pong/assets/",
			"cute_cafe_pong/assets/sprites/"
		};
		for (const char* base : bases) {
			if (bgTexture.loadFromFile(std::string(base) + filename)) return true;
		}
		return false;
	};

	// Load the requested background image
	if (!tryLoadBG("background-sprite.png")) {
		// No background found; leave pink clear as fallback
	} else {
		bgTexture.setSmooth(true);
		bgSprite.setTexture(bgTexture);
		// Fit background to window size while preserving aspect ratio
		sf::Vector2u texSize = bgTexture.getSize();
		if (texSize.x > 0 && texSize.y > 0) {
			float scaleX = 800.f / static_cast<float>(texSize.x);
			float scaleY = 600.f / static_cast<float>(texSize.y);
			float scale = std::max(scaleX, scaleY);
			bgSprite.setScale(scale, scale);
			// Center the background in window
			sf::FloatRect b = bgSprite.getGlobalBounds();
			bgSprite.setPosition((800.f - b.width) * 0.5f, (600.f - b.height) * 0.5f);
		}
	}

	foodBall.setSpeed(kBaseBallSpeed);

	// Configure HUD fonts/text
	const sf::Font* comboFont = combo.getTextObject().getFont();
	bool hudLoaded = false;
	if (!comboFont) {
		static const char* fontCandidates[] = {
			"assets/sprites/cafe_font.ttf",
			"assets/cafe_font.ttf",
			"../assets/sprites/cafe_font.ttf",
			"../assets/cafe_font.ttf",
			"/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
			"/usr/share/fonts/truetype/freefont/FreeSansBold.ttf"
		};
		for (const char* path : fontCandidates) {
			if (hudFont.loadFromFile(path)) {
				hudLoaded = true;
				break;
			}
		}
	}

	if (comboFont) {
		scoreText.setFont(*comboFont);
		resultText.setFont(*comboFont);
	} else if (hudLoaded) {
		scoreText.setFont(hudFont);
		resultText.setFont(hudFont);
	}

	scoreText.setCharacterSize(36);
	scoreText.setFillColor(sf::Color(255, 248, 247));
	scoreText.setOutlineColor(sf::Color(199, 112, 125));
	scoreText.setOutlineThickness(2.f);
	scoreText.setStyle(sf::Text::Bold);

	resultText.setCharacterSize(48);
	resultText.setFillColor(sf::Color(255, 240, 245));
	resultText.setOutlineColor(sf::Color(180, 80, 110));
	resultText.setOutlineThickness(2.5f);
	resultText.setStyle(sf::Text::Bold);

	resetMatch();
}

void Game::run()
{
	sf::Clock clock;
	while (window.isOpen())
	{
		float dt = clock.restart().asSeconds();
		handleInput(dt);
		update(dt);
		render();
	}
}

void Game::handleInput(float dt)
{
	sf::Event event;
	while (window.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			window.close();
		}
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				window.close();
			}
			if (gameOver && (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::R))
			{
				resetMatch();
			}
		}
	}

	if (gameOver)
	{
		girlInputVelY = 0.f;
		girl.setState(Player::State::Idle);
		return;
	}

	// W/S moves girl vertically, otherwise idle
	bool w = sf::Keyboard::isKeyPressed(sf::Keyboard::W);
	bool s = sf::Keyboard::isKeyPressed(sf::Keyboard::S);
	girlInputVelY = 0.f;
	if (w && !s) {
		girl.moveUp(dt);
		girlInputVelY = -girl.getSpeed();
	}
	else if (s && !w) {
		girl.moveDown(dt);
		girlInputVelY = girl.getSpeed();
	}

	// Hit key queues a powered return window
	bool hit = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
	if (hit) {
		girl.setState(Player::State::Hit);
		girlSwingQueued = true;
		girlSwingTimer = 0.25f; // hold swing for a short window
	}

	if (!w && !s && !hit && girlSwingTimer <= 0.f) {
		girl.setState(Player::State::Idle);
	}
}

void Game::update(float dt)
{
	girl.update(dt);
	if (gameOver)
		return;

	if (girlSwingTimer > 0.f) {
		girlSwingTimer = std::max(0.f, girlSwingTimer - dt);
		if (girlSwingTimer <= 0.f)
			girlSwingQueued = false;
	}

	// AI follows the ball's Y
	// Simple prediction: estimate future Y by projecting current velocity
	float predictTime = 0.2f; // look-ahead
	float predictedY = foodBall.getPosition().y + foodBall.getVelocity().y * predictTime;
	// Clamp prediction to window bounds
	if (predictedY < 0.f) predictedY = 0.f;
	if (predictedY > 600.f) predictedY = 600.f;
	float prevAiY = aiPaddle.getShape().getPosition().y;
	aiPaddle.update(dt, predictedY);
	float aiVelY = 0.f;
	if (dt > 0.f)
		aiVelY = (aiPaddle.getShape().getPosition().y - prevAiY) / dt;

	// Update ball
	foodBall.update(dt);

	bool playerHit = foodBall.collideWithPaddle(girl.getBounds(), true, girlInputVelY);
	bool aiHit = foodBall.collideWithPaddle(aiPaddle.getBounds(), false, aiVelY);

	if (playerHit && girlSwingQueued)
	{
		float boostedSpeed = std::min(foodBall.getSpeed() + 35.f, kMaxBallSpeed);
		foodBall.setSpeed(boostedSpeed);
		girlSwingQueued = false;
		girlSwingTimer = 0.f;
	}

	if (playerHit || aiHit)
	{
		if (!lastHitFrame)
			combo.increment();
		lastHitFrame = true;
	}
	else
	{
		lastHitFrame = false;
	}

	sf::FloatRect bounds = foodBall.getBounds();
	float windowWidth = static_cast<float>(window.getSize().x);
	if (bounds.left + bounds.width < 0.f)
	{
		onPoint(false);
		return;
	}
	if (bounds.left > windowWidth)
	{
		onPoint(true);
		return;
	}
}

void Game::render()
{
	window.clear(sf::Color(255, 182, 193)); // pastel pink base
	// Draw background first (if loaded); otherwise the clear color shows
	if (bgTexture.getSize().x > 0 && bgTexture.getSize().y > 0) {
		window.draw(bgSprite);
	}
	// Draw actors
	window.draw(girl.getSprite());
	window.draw(aiPaddle.getShape());
	window.draw(foodBall.getSprite());
	window.draw(scoreText);
	window.draw(resultText);
	window.draw(combo.getIconSprite());
	window.draw(combo.getTextObject());
	window.display();
}

void Game::resetMatch()
{
	playerScore = 0;
	aiScore = 0;
	gameOver = false;
	combo.reset();
	lastHitFrame = false;
	girlSwingQueued = false;
	girlSwingTimer = 0.f;
	foodBall.setSpeed(kBaseBallSpeed);
	foodBall.reset();

	// Re-center paddles and player
	girl.setState(Player::State::Idle);
	auto girlBounds = girl.getBounds();
	float windowHeight = static_cast<float>(window.getSize().y);
	float girlY = (windowHeight - girlBounds.height) * 0.5f;
	girl.getSprite().setPosition(50.f, girlY);
	float aiY = (windowHeight - aiPaddle.getShape().getSize().y) * 0.5f;
	float aiX = aiPaddle.getShape().getPosition().x;
	aiPaddle.getShape().setPosition(aiX, aiY);

	updateScoreboard();
}

void Game::updateScoreboard()
{
	scoreText.setString(std::to_string(playerScore) + " - " + std::to_string(aiScore));
	sf::FloatRect scoreBounds = scoreText.getLocalBounds();
	scoreText.setOrigin(scoreBounds.left + scoreBounds.width * 0.5f, scoreBounds.top + scoreBounds.height * 0.5f);
	scoreText.setPosition(static_cast<float>(window.getSize().x) * 0.5f, 32.f);

	if (gameOver)
	{
		std::string message = (playerScore > aiScore) ? "Sweet Victory!" : "Cafe Rival Wins!";
		message += "\nPress Enter or Space to replay";
		resultText.setString(message);
		sf::FloatRect resBounds = resultText.getLocalBounds();
		resultText.setOrigin(resBounds.left + resBounds.width * 0.5f, resBounds.top + resBounds.height * 0.5f);
		resultText.setPosition(static_cast<float>(window.getSize().x) * 0.5f, static_cast<float>(window.getSize().y) * 0.5f - 20.f);
	}
	else
	{
		resultText.setString("");
		resultText.setOrigin(0.f, 0.f);
	}
}

void Game::onPoint(bool playerScored)
{
	if (playerScored)
		++playerScore;
	else
		++aiScore;

	combo.reset();
	lastHitFrame = false;
	girlSwingQueued = false;
	girlSwingTimer = 0.f;
	girlInputVelY = 0.f;
	float windowHeight = static_cast<float>(window.getSize().y);
	girl.setState(Player::State::Idle);
	sf::FloatRect girlBounds = girl.getBounds();
	float girlCenterY = (windowHeight - girlBounds.height) * 0.5f;
	girl.getSprite().setPosition(50.f, girlCenterY);
	float aiX = aiPaddle.getShape().getPosition().x;
	float aiY = (windowHeight - aiPaddle.getShape().getSize().y) * 0.5f;
	aiPaddle.getShape().setPosition(aiX, aiY);

	bool reachedWin = (playerScore >= 5 || aiScore >= 5);
	if (reachedWin)
	{
		gameOver = true;
		// Freeze ball at center
		foodBall.reset();
		foodBall.setVelocity({0.f, 0.f});
		girl.setState(playerScore > aiScore ? Player::State::Happy : Player::State::Sad);
		updateScoreboard();
		return;
	}

	foodBall.setSpeed(kBaseBallSpeed);
	// Serve towards the player who missed
	bool serveRight = playerScored;
	foodBall.reset(serveRight);
	updateScoreboard();
}

