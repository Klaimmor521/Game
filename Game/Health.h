#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include <iostream>

class Health
{
private:
	sf::Text healthText;
	sf::Font font;
	Player player;
public:
	void initialize();
	void load()
	{
		if (font.loadFromFile("Assets/Fonts/PixeloidMono-d94EV.ttf"))
			healthText.setFont(font);
		healthText.setFillColor(sf::Color::Black);
		healthText.setScale(sf::Vector2f(2, 2));
	}
	void inline update()
	{
		healthText.setString("Health: " + std::to_string(player.health));
	}
	void inline draw(sf::RenderWindow& window)
	{
		window.draw(healthText);
	}
};