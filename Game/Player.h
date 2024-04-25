#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"
#include "MathFunctions.h"
#include <iostream>

class Player
{
private:
	sf::Texture texture; //Just image(texture)
	sf::Texture bulletTexture; 
	std::vector<sf::Sprite> bulletsSprite;
	const float BULLETSPEED = 0.5f;
    const float PLAYERSPEED = 4.0f;
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
public:
    int health = 100;
	sf::Sprite sprite; //Sprite
	sf::Sprite bulletSprite; 
public:
	void initialize();
	void load();

	void inline update(Enemy& enemy, float deltaTime)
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

        //Check left button mouse and bullets
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            bulletsSprite.push_back(bulletSprite);
            bulletsSprite[bulletsSprite.size() - 1].setPosition(sprite.getPosition());
        }
        for (int i = 0; i < bulletsSprite.size(); i++)
        {
            sf::Vector2f bulletDirection = enemy.sprite.getPosition() - bulletsSprite[i].getPosition();
            bulletDirection = MathFunctions::normalizeVector(bulletDirection);
            bulletsSprite[i].setPosition(bulletsSprite[i].getPosition() + bulletDirection * BULLETSPEED * deltaTime);
        }

        //Collisions
        boundingRectangle.setPosition(sprite.getPosition());
        if (MathFunctions::checkCollisions(sprite.getGlobalBounds(), enemy.sprite.getGlobalBounds()))
            std::cout << "Collision!!!" << "\n";
	}
    void inline draw(sf::RenderWindow& window)
    {
        window.draw(sprite);
        window.draw(boundingRectangle);
        for (auto bullet : bulletsSprite)
            window.draw(bullet);
    }
};