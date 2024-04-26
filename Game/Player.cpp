#include "Player.h"
#include "MathFunctions.h"
#include "Health.h"

Player::Player() : PLAYERSPEED(5.0f), health(100) {}

Player::~Player() {}

void Player::initialize(Health& healthStatus)
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    //boundingRectangle.setOutlineColor(sf::Color::Green);
    //boundingRectangle.setOutlineThickness(3);
    size = sf::Vector2i(64, 64); //Size of Sprite
    healthStatus.setHealth(health);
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
}

void Player::reduceHealth(int damage, Health& healthStatus)
{
    health -= damage;
    healthStatus.setHealth(health);
}