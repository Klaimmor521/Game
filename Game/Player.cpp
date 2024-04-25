#include "Player.h"
#include "MathFunctions.h"

void Player::initialize() 
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    boundingRectangle.setOutlineColor(sf::Color::Green);
    boundingRectangle.setOutlineThickness(3);
    size = sf::Vector2i(64, 64); //Size of Sprite
}   

void Player::load() 
{
    if (texture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
    {
        sprite.setTexture(texture);
        sprite.setPosition(sf::Vector2f(850, 450)); //Default position for Molecule
        sprite.scale(sf::Vector2f(3, 3)); //Scale Molecule
        boundingRectangle.setSize(sf::Vector2f(size.x * 3, size.y * 3)); //Size for Collision
    }

    if (bulletTexture.loadFromFile("Assets/Textures/Aim/Pozitron.png"))
    {
        bulletSprite.setTexture(bulletTexture);
        bulletSprite.scale(sf::Vector2f(2.8, 2.8));
    }
}