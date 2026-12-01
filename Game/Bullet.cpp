#include "Bullet.h"
#include "Player.h"
#include "Enemy.h"
#include <iostream>

Bullet::Bullet() : BULLETDAMAGE(25), BULLETSPEED(0.5f), maxFireRate(900.0f), fireRateTimerPlayer(0), MAXDISTANCE(600.0f), directionVector(0.0f, 0.0f), traveledDistance(0.0f), isPlayerBullet(true) {}

Bullet::Bullet(const Bullet& other) : BULLETDAMAGE(other.BULLETDAMAGE), BULLETSPEED(other.BULLETSPEED), fireRateTimerPlayer(other.fireRateTimerPlayer), MAXDISTANCE(other.MAXDISTANCE), traveledDistance(other.traveledDistance), isPlayerBullet(other.isPlayerBullet), maxFireRate(other.maxFireRate)
{
    bulletTexture = other.bulletTexture;
    bulletSprite = other.bulletSprite;
}

Bullet::Bullet(int damage, float maxDistance, float speed, bool isPlayerBullet) : BULLETDAMAGE(damage), MAXDISTANCE(maxDistance), BULLETSPEED(speed), fireRateTimerPlayer(0), traveledDistance(0.0f), isPlayerBullet(isPlayerBullet), maxFireRate(900.0f) {}

Bullet::~Bullet() {}

Creature* Bullet::clone() const
{
    return new Bullet(*this);
}

void Bullet::initialize() {}

void Bullet::update(Enemy& enemy, Player& player, float deltaTime, sf::Vector2f& mousePosition, Health& healthStatus)
{
    if (isPlayerBullet)
    {
        fireRateTimerPlayer += deltaTime;
        if (player.health > 0 && (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && fireRateTimerPlayer >= maxFireRate))
        {
            auto bullet = std::make_unique<Bullet>(BULLETDAMAGE, MAXDISTANCE, BULLETSPEED, true);
            bullet->load(player.bulletTexture, 2.8f);
            bullet->bulletSprite.setPosition(player.sprite.getPosition());
            bullet->directionVector = MathFunctions::normalizeVector(mousePosition - player.sprite.getPosition());
            bulletsSprite.push_back(std::move(bullet));
            fireRateTimerPlayer = 0; //Reset timer
        }
    }

    // Enemy's bullet
    else 
    {
        if (enemy.health > 0  && enemy.fireRateTimer >= maxFireRate)
        {
            auto bullet = std::make_unique<Bullet>(BULLETDAMAGE, MAXDISTANCE, BULLETSPEED, false);
            bullet->load(enemy.bulletTexture, 2.8f);
            bullet->bulletSprite.setPosition(enemy.sprite.getPosition());
            bullet->directionVector = MathFunctions::normalizeVector(player.sprite.getPosition() - enemy.sprite.getPosition());
            bulletsSprite.push_back(std::move(bullet));
            enemy.fireRateTimer = 0;
        }
    }

    for (int i = 0; i < bulletsSprite.size();)
    {
        float travelThisFrame = BULLETSPEED * deltaTime;
        bulletsSprite[i]->bulletSprite.move(bulletsSprite[i]->directionVector * travelThisFrame);
        bulletsSprite[i]->traveledDistance += travelThisFrame;

        if (isPlayerBullet) 
        {
            //Player bullet hits enemy
            if (enemy.health > 0 && MathFunctions::checkCollisions(bulletsSprite[i]->bulletSprite.getGlobalBounds(), enemy.sprite.getGlobalBounds())) 
            {
                enemy.reduceHealth(BULLETDAMAGE);
                bulletsSprite.erase(bulletsSprite.begin() + i);
            }
            else if (bulletsSprite[i]->traveledDistance >= MAXDISTANCE) 
                bulletsSprite.erase(bulletsSprite.begin() + i);
            else 
                ++i;
        }
        else 
        {
            //Enemy bullet hits player
            if (player.health > 0 && MathFunctions::checkCollisions(bulletsSprite[i]->bulletSprite.getGlobalBounds(), player.sprite.getGlobalBounds())) 
            {
                player.reduceHealth(BULLETDAMAGE, healthStatus);
                bulletsSprite.erase(bulletsSprite.begin() + i);
            }
            else if (bulletsSprite[i]->traveledDistance >= MAXDISTANCE) 
                bulletsSprite.erase(bulletsSprite.begin() + i);
            else 
                ++i;
        }
    }
}

void Bullet::load(const sf::Texture& texture, float scale)
{
    bulletSprite.setTexture(texture);
    bulletSprite.scale(sf::Vector2f(scale, scale));
}