#pragma once
#include <SFML/Graphics.hpp>

class Health
{
private:
	sf::Font font;
public:
	sf::Text healthText;
public:
	void initialize();
	void setHealth(int health);
	void load()
	{
		if (font.loadFromFile("Assets/Fonts/PixeloidMono-d94EV.ttf"))
			healthText.setFont(font);
		healthText.setFillColor(sf::Color::Black);
		healthText.setScale(sf::Vector2f(2, 2));
	}
	void inline update()
	{

	}
	void inline draw(sf::RenderWindow& window)
	{
		window.draw(healthText);
	}
};