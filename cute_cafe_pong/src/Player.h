// Module 2: Player (Girl Character)
#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>

class Player {
public:
	enum class State { Idle, Up, Down, Left, Right, Hit, Sad, Happy, Win };

	Player();

	void update(float dt);
	void moveUp(float dt);
	void moveDown(float dt);
	void moveLeft(float dt);
	void moveRight(float dt);
	void setState(State s);
	float getSpeed() const { return speed; }

	sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
	sf::Sprite& getSprite() { return sprite; }

private:
	sf::Sprite sprite;
	std::unordered_map<State, sf::Texture> textures;
	float speed = 300.f; // pixels per second

	void loadTextures();
	bool tryLoadTexture(sf::Texture& tex, const std::string& filename) const;
};

