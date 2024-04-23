#pragma once
#include <SFML/Graphics.hpp>

class Enemy
{
public:
	sf::Texture texture; //Just image(texture)
	sf::Sprite sprite; //Sprite
public:
	void initialize();
	void load();
	void update();
	void draw(sf::RenderWindow& window);
};