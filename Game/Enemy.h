#pragma once
#include <SFML/Graphics.hpp>
#include "MathFunctions.h"
#include "Bullet.h"
#include <iostream>

class Enemy
{
private:
	sf::Texture texture; //Just image(texture)
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
	sf::Texture bulletTexture;
	float const ENEMYSPEED;
	float maxFireRate;
	float fireRateTimer;
public:
	float detectionRadius;
	int health;
	sf::Sprite sprite; //Sprite
public:
	Enemy();
	~Enemy();
	void reduceHealth(int damage);
	void initialize();
	void load();
	void shoot(sf::Vector2f target, std::vector<BulletInstance>& bullets);
	void inline update(float deltaTime, sf::Vector2f playerPosition, std::vector<BulletInstance>& bullets)
	{
		fireRateTimer += deltaTime;
		if (health > 0) 
		{
			sf::Vector2f direction = playerPosition - sprite.getPosition();
			float distance = sqrt(pow(direction.x, 2) + pow(direction.y, 2));

			if (distance <= detectionRadius) 
			{
				direction = MathFunctions::normalizeVector(direction);
				sprite.move(direction * ENEMYSPEED * deltaTime);
			}
			if (distance <= detectionRadius && fireRateTimer >= maxFireRate)
			{
				shoot(playerPosition, bullets);
				fireRateTimer = 0; 
			}

			boundingRectangle.setPosition(sprite.getPosition());
		}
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