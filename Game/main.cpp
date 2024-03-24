#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    //---Initialization---
    sf::ContextSettings settings;
    settings.antialiasingLevel = 10;
    sf::RenderWindow window(sf::VideoMode(900, 700), "Molive", sf::Style::Default, settings);

    //---Load---
    sf::Texture playerTexture; //Just image
    sf::Sprite playerSprite; //Do whatever you want(rotate or scale, move)
    playerSprite.scale(sf::Vector2f(2, 2)); //Scale Molecula
    playerSprite.setOrigin(sf::Vector2f(-195, -200)); //Default position for Molecula
    if (playerTexture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
    {
        playerSprite.setTexture(playerTexture);
    }

    //---Game loop---
    while (window.isOpen())
    {
        //---Update loop---
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        sf::Vector2f position = playerSprite.getPosition(); //Get current player position
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            playerSprite.setPosition(position + sf::Vector2f(0.1f, 0.0f));//Set position where we add to vector value

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            playerSprite.setPosition(position + sf::Vector2f(-0.1f, 0.0f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, -0.1f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, 0.1f));

        //---Draw section---
        window.clear(sf::Color::Black);
        window.draw(playerSprite);
        window.display();
    }
}