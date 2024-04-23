#include "Enemy.h"

void Enemy::initialize()
{
}

void Enemy::load()
{
    if (texture.loadFromFile("Assets/Textures/Characters/AtomWithElectrons.png"))
    {
        sprite.setTexture(texture);
        sprite.scale(sf::Vector2f(2.6, 2.6));
        sprite.setPosition(sf::Vector2f(500, 500));
    }
}

void Enemy::update()
{
}

void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}