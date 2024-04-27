#include "Enemy.h"

Enemy::Enemy() : health(100), detectionRadius(700.0f), ENEMYSPEED(0.2f), maxFireRate(900.0f), fireRateTimer(0), BULLETDAMAGE(25) {}

Enemy::~Enemy() {}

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
        sprite.scale(sf::Vector2f(2.6, 2.6));
        sprite.setPosition(sf::Vector2f(500, 500));
        boundingRectangle.setSize(sf::Vector2f(size.x * 2.6, size.y * 2.6));
    }
    if (bulletTexture.loadFromFile("Assets/Textures/Aim/Electron.png"));
}

void Enemy::shoot(sf::Vector2f target, std::vector<BulletInstance>& bullets)
{
    BulletInstance bullet;
    bullet.sprite.setTexture(bulletTexture);
    bullet.sprite.setPosition(sprite.getPosition());
    bullet.sprite.scale(sf::Vector2f(2.8, 2.8));
    bullet.direction = MathFunctions::normalizeVector(target - sprite.getPosition());
    bullet.traveledDistance = 0.0f;
    bullets.push_back(bullet);
}

void Enemy::reduceHealth(int damage)
{
    health -= damage;
}