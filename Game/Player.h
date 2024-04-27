#pragma once
#include <SFML/Graphics.hpp>
#include "Bullet.h"
#include "MathFunctions.h"
#include "Health.h"

class Player
{
private:
	sf::Texture texture; //Just image(texture)
    const float PLAYERSPEED;
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
public:
    int health;
	sf::Sprite sprite; //Sprite
public:
    Player();
    ~Player();
    void reduceHealth(int damage, Health& healthStatus);
	void initialize(Health& healthStatus);
	void load();

	void inline update(Enemy& enemy, float deltaTime, Health& healthStatus)
	{
        //Player move
        sf::Vector2f position = sprite.getPosition(); //Get current player position
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            sprite.setPosition(position + sf::Vector2f(0.1f, 0.0f) * PLAYERSPEED * deltaTime); //Set position where we add to vector value

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            sprite.setPosition(position + sf::Vector2f(-0.1f, 0.0f) * PLAYERSPEED * deltaTime);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            sprite.setPosition(position + sf::Vector2f(0.0f, -0.1f) * PLAYERSPEED * deltaTime);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            sprite.setPosition(position + sf::Vector2f(0.0f, 0.1f) * PLAYERSPEED * deltaTime);

        //Collisions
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