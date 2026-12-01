#pragma once
#include <SFML/Graphics.hpp>
#include "MathFunctions.h"
#include "Creature.h"

class Player;
class Enemy;
class Health;

class Bullet : public Creature
{
	private:
		sf::Vector2f directionVector;
		const int BULLETDAMAGE;
		const float MAXDISTANCE;
		float maxFireRate;
		float traveledDistance;
		float fireRateTimerPlayer;
		bool isPlayerBullet;
		const float BULLETSPEED;
	public:
		sf::Texture bulletTexture;
		sf::Sprite bulletSprite;
		std::vector<std::unique_ptr<Bullet>> bulletsSprite;
	public:
		Bullet();
		Bullet(const Bullet& other);
		Bullet(int damage, float maxDistance, float speed, bool isPlayerBullet);
		~Bullet();
		virtual Creature* clone() const override;
		void initialize();
		void load(const sf::Texture& texture, float scale);
		void update(Enemy& enemy, Player& player, float deltaTime, sf::Vector2f& mousePosition, Health& healthStatus);
		void inline draw(sf::RenderWindow& window)
		{
			for (auto& bullet : bulletsSprite)
				window.draw(bullet->bulletSprite);
		}
};