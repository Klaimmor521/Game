#include "Enemy.h"

void Enemy::initialize()
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    boundingRectangle.setOutlineColor(sf::Color::Red);
    boundingRectangle.setOutlineThickness(3);
    size = sf::Vector2i(32, 32);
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
}

void Enemy::update()
{
    boundingRectangle.setPosition(sprite.getPosition());
}

void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
    window.draw(boundingRectangle);
}