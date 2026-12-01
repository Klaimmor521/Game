#pragma once
#include <SFML/Graphics.hpp>
#include "Bullet.h"
#include "Health.h"
#include "Player.h"

class Enemy
{
private:
	sf::Texture texture;
	sf::RectangleShape boundingRectangle;
	sf::Vector2i size;
	float const ENEMYSPEED;
	int const BULLETDAMAGE;
	float maxFireRate;
	float detectionRadius;
	Spawner* bulletSpawner;
	Bullet bullet;
public:
	float fireRateTimer;
	int health;
	sf::Sprite sprite;
	sf::Texture bulletTexture;
public:
	Enemy(Spawner* spawner);
	~Enemy();
	void reduceHealth(int damage);
	void initialize();
	void load();
	void inline update(float deltaTime, sf::Vector2f playerPosition, Player& player, Health& healthStatus, sf::Vector2f& mousePosition)
	{
		fireRateTimer += deltaTime;
		if (health > 0)
		{
			sf::Vector2f direction = playerPosition - sprite.getPosition();
			double distance = sqrt(pow(direction.x, 2) + pow(direction.y, 2));
			if (player.health > 0)
			{
				//Move to player
				if (distance <= detectionRadius)
				{
					direction = MathFunctions::normalizeVector(direction);
					sprite.move(direction * ENEMYSPEED * deltaTime);
				}
				//Shoot player
				if (distance <= detectionRadius)
				{
					bullet.update(*this, player, deltaTime, mousePosition, healthStatus);
				}
			}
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