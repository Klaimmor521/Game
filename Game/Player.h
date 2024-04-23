#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"

class Player
{
private:
	sf::Texture texture; //Just image(texture)
	sf::Texture bulletTexture; 
	std::vector<sf::Sprite> bulletsSprite;
	float bulletSpeed = 0.5f;
public:
	sf::Sprite sprite; //Sprite
	sf::Sprite bulletSprite; //Sprite
public:
	void initialize();
	void load();
	void update(Enemy& enemy);
	void draw(sf::RenderWindow& window);
};