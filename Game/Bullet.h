#pragma once
#include <SFML/Graphics.hpp>
#include "MathFunctions.h"
#include "Enemy.h"
#include "Player.h"

class Player;

struct BulletInstance 
{
	sf::Sprite sprite;
	sf::Vector2f direction;
};

class Bullet
{
public:
	sf::Texture bulletTexture;
	std::vector<BulletInstance> bulletsSprite;
	sf::Sprite bulletSprite;
	const float BULLETSPEED;
	const int BULLETDAMAGE;
	float maxFireRate;
	int direction;
	float fireRateTimer;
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