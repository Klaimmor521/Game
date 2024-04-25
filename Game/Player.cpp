#include "Player.h"
#include "MathFunctions.h"
#include <iostream>

void Player::initialize() 
{
    boundingRectangle.setFillColor(sf::Color::Transparent);
    boundingRectangle.setOutlineColor(sf::Color::Green);
    boundingRectangle.setOutlineThickness(3);
    size = sf::Vector2i(64, 64);
}   

void Player::load() 
{
    if (texture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
    {
        sprite.setTexture(texture);
        sprite.setPosition(sf::Vector2f(850, 450)); //Default position for Molecule
        sprite.scale(sf::Vector2f(3, 3)); //Scale Molecule
        boundingRectangle.setSize(sf::Vector2f(size.x * 3, size.y * 3));
    }

    if (bulletTexture.loadFromFile("Assets/Textures/Aim/Pozitron.png"))
    {
        bulletSprite.setTexture(bulletTexture);
        bulletSprite.scale(sf::Vector2f(2.8, 2.8));
    }
}

void Player::update(Enemy& enemy) 
{
    //Player move
    sf::Vector2f position = sprite.getPosition(); //Get current player position
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        sprite.setPosition(position + sf::Vector2f(0.1f, 0.0f)); //Set position where we add to vector value

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        sprite.setPosition(position + sf::Vector2f(-0.1f, 0.0f));

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        sprite.setPosition(position + sf::Vector2f(0.0f, -0.1f));

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        sprite.setPosition(position + sf::Vector2f(0.0f, 0.1f));

    //Check left button mouse and bullets
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        bulletsSprite.push_back(bulletSprite);
        bulletsSprite[bulletsSprite.size() - 1].setPosition(sprite.getPosition());
    }
    for (int i = 0; i < bulletsSprite.size(); i++)
    {
        sf::Vector2f bulletDirection = enemy.sprite.getPosition() - bulletsSprite[i].getPosition();
        bulletDirection = MathFunctions::normalizeVector(bulletDirection);
        bulletsSprite[i].setPosition(bulletsSprite[i].getPosition() + bulletDirection * bulletSpeed);
    }

    boundingRectangle.setPosition(sprite.getPosition());

    if (MathFunctions::checkCollisions(sprite.getGlobalBounds(), enemy.sprite.getGlobalBounds()))
    {
        std::cout << "Collision!!!" << "\n";
    }
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
    window.draw(boundingRectangle);

    for (int i = 0; i < bulletsSprite.size(); i++)
    {
        window.draw(bulletsSprite[i]);
    }
}