#pragma once
#include <SFML/Graphics.hpp>
#include "MathFunctions.h"
#include "Health.h"
#include "Spawner.h"
#include "Bullet.h" //<-pay attention

class Enemy;

class Player
{
private:
	sf::Texture texture;
    const float PLAYERSPEED;
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
    Spawner* bulletSpawner;
    Bullet bullet;
public:
    int health;
	sf::Sprite sprite;
    sf::Texture bulletTexture;
public:
    Player(Spawner* spawner);
    ~Player();
    void reduceHealth(int damage, Health& healthStatus);
	void initialize(Health& healthStatus);
	void load();

	void inline update(float deltaTime, int health, sf::Vector2f mousePosition, Enemy& enemy, Health& healthStatus)
	{
        if (health > 0)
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

            //Update bullets
            bullet.update(enemy, *this, deltaTime, mousePosition, healthStatus);
        }
	}
    void inline draw(sf::RenderWindow& window)
    {
        if (health > 0)
        {
            window.draw(sprite);
            window.draw(boundingRectangle);
            bullet.draw(window);
        }
    }
};