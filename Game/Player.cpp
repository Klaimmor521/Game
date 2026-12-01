#include "Player.h"

Player::Player(Spawner* spawner) : PLAYERSPEED(5.0f), health(100), bulletSpawner(spawner), bullet() {}

Player::~Player() 
{
    /*delete bulletSpawner;*/
}

void Player::initialize(Health& healthStatus)
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    size = sf::Vector2i(64, 64); //Size of Sprite
    healthStatus.setHealth(health);
}   

void Player::load() 
{
    if (texture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
    {
        sprite.setTexture(texture);
        sprite.setPosition(sf::Vector2f(850.0f, 450.0f)); //Default position for Molecule
        sprite.scale(sf::Vector2f(3.0f, 3.0f)); //Scale Molecule
        boundingRectangle.setSize(sf::Vector2f(size.x * 3.0f, size.y * 3.0f)); //Size for Collision
    }

    bulletTexture.loadFromFile("Assets/Textures/Aim/Pozitron.png");
}

void Player::reduceHealth(int damage, Health& healthStatus)
{
    health -= damage;
    healthStatus.setHealth(health);
}