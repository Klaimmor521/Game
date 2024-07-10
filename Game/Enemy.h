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
	sf::Texture bulletTexture;
	float const ENEMYSPEED;
	int const BULLETDAMAGE;
	float maxFireRate;
	float fireRateTimer;
	float detectionRadius;
public:
	int health;
	sf::Sprite sprite;
public:
	Enemy();
	~Enemy();
	void reduceHealth(int damage);
	void initialize();
	void load();
	void shoot(sf::Vector2f target, std::vector<BulletInstance>& bullets);
	void inline update(float deltaTime, sf::Vector2f playerPosition, std::vector<BulletInstance>& bullets, Player& player, Health& healthT)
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
				if (distance <= detectionRadius && fireRateTimer >= maxFireRate)
				{
					shoot(playerPosition, bullets);
					fireRateTimer = 0;
				}
			}
			for (int i = 0; i < bullets.size(); i++)
			{
				if (player.health > 0 && MathFunctions::checkCollisions(bullets[i].sprite.getGlobalBounds(), player.sprite.getGlobalBounds()))
				{
					player.reduceHealth(BULLETDAMAGE, healthT);
					bullets.erase(bullets.begin() + i);
				}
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