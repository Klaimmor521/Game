#pragma once
#include <SFML/Graphics.hpp>

class Enemy
{
private:
	sf::Texture texture; //Just image(texture)
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
	int health = 100;
public:
	sf::Sprite sprite; //Sprite
public:
	void initialize();
	void load();
	void inline update(float deltaTime)
	{
		boundingRectangle.setPosition(sprite.getPosition());
	}
	void inline draw(sf::RenderWindow& window)
	{
		window.draw(sprite);
		window.draw(boundingRectangle);
	}
};