#pragma once
#include <SFML/Graphics.hpp>

class Enemy
{
private:
	sf::Texture texture; //Just image(texture)
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
public:
	int health;
	sf::Sprite sprite; //Sprite
public:
	Enemy();
	~Enemy();
	void reduceHealth(int damage);
	void initialize();
	void load();
	void inline update(float deltaTime)
	{
		if(health > 0)
			boundingRectangle.setPosition(sprite.getPosition());
	}
	void inline draw(sf::RenderWindow& window)
	{
		if (health > 0)
		{
			window.draw(sprite);
			window.draw(boundingRectangle);
		}
	}
};