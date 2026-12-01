#include "Enemy.h"
// Bullet class for the Player only. To make Bullet class for Enemy we need to assign properties for Enemy, like not using the usual constructors, but assign parameters for Enemy

Enemy::Enemy(Spawner* spawner) : health(100), detectionRadius(700.0f), ENEMYSPEED(0.2f), maxFireRate(900.0f), fireRateTimer(0), BULLETDAMAGE(25), bulletSpawner(spawner), bullet(BULLETDAMAGE, 600.0f, 0.5f, false) {}

Enemy::~Enemy()
{
    /*delete bulletSpawner;*/
}

void Enemy::initialize()
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    size = sf::Vector2i(32, 32); //Size of Sprite
}

void Enemy::load()
{
    if (texture.loadFromFile("Assets/Textures/Characters/AtomWithElectrons.png"))
    {
        sprite.setTexture(texture);
        sprite.scale(sf::Vector2f(2.6f, 2.6f));
        sprite.setPosition(sf::Vector2f(500, 500));
        boundingRectangle.setSize(sf::Vector2f(size.x * 2.6f, size.y * 2.6f));
    }

    bulletTexture.loadFromFile("Assets/Textures/Aim/Electron.png");
}

void Enemy::reduceHealth(int damage)
{
    health -= damage;
}