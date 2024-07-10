#pragma once
#include <SFML/Graphics.hpp>
#include "MathFunctions.h"

class Player;
class Enemy;

struct BulletInstance 
{
	sf::Sprite sprite;
	sf::Vector2f direction;
	float traveledDistance = 0;
};

class Bullet
{
private:
	sf::Texture bulletTexture;
	std::vector<BulletInstance> bulletsSprite;
	sf::Sprite bulletSprite;
	const int BULLETDAMAGE;
	const float MAXDISTANCE;
	float maxFireRate;
	float fireRateTimer;
	int direction;
public:
	const float BULLETSPEED;
public:
	void initialize();
	void load();
	Bullet();
	~Bullet();
	void update(Enemy& enemy, Player& player, float deltaTime, sf::Vector2f& mousePosition);
	void inline draw(sf::RenderWindow& window)
	{
        for (auto& bullet : bulletsSprite)
            window.draw(bullet.sprite);
	}
};