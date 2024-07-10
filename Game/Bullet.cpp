#include "Bullet.h"
#include "Player.h"
#include "Enemy.h"

Bullet::Bullet() : BULLETDAMAGE(25), BULLETSPEED(0.5f), maxFireRate(900.0f), fireRateTimer(0), direction(0), MAXDISTANCE(600.0f) {}

Bullet::~Bullet() {}

void Bullet::initialize() {}

void Bullet::update(Enemy& enemy, Player& player, float deltaTime, sf::Vector2f& mousePosition)
{
    fireRateTimer += deltaTime;
    if (player.health > 0 && (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && fireRateTimer >= maxFireRate))
    {
        BulletInstance newBullet;
        newBullet.sprite.setTexture(bulletTexture);
        newBullet.sprite.setPosition(player.sprite.getPosition());
        newBullet.sprite.scale(sf::Vector2f(2.8, 2.8));
        newBullet.direction = MathFunctions::normalizeVector(mousePosition - player.sprite.getPosition());
        bulletsSprite.push_back(newBullet);
        fireRateTimer = 0; //Reset timer
    }

    for (int i = 0; i < bulletsSprite.size(); i++) 
    {
        float travelThisFrame = BULLETSPEED * deltaTime;
        bulletsSprite[i].sprite.move(bulletsSprite[i].direction * travelThisFrame);
        bulletsSprite[i].traveledDistance += travelThisFrame;

        if (enemy.health > 0 && MathFunctions::checkCollisions(bulletsSprite[i].sprite.getGlobalBounds(), enemy.sprite.getGlobalBounds()))
        {
            enemy.reduceHealth(BULLETDAMAGE);
            bulletsSprite.erase(bulletsSprite.begin() + i);
        }
        else if (bulletsSprite[i].traveledDistance >= MAXDISTANCE)
            bulletsSprite.erase(bulletsSprite.begin() + i);
        else
            ++i;
    }
}

void Bullet::load()
{
    if (bulletTexture.loadFromFile("Assets/Textures/Aim/Pozitron.png"))
    {
        bulletSprite.setTexture(bulletTexture);
        bulletSprite.scale(sf::Vector2f(2.8, 2.8));
    }
}