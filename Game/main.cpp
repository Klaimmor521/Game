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
    sf::Sprite playerSprite; //Do whatever you want(rotate or scale)
    if (playerTexture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
    {
        std::cout << "Image loaded!";
        playerSprite.setTexture(playerTexture);
    }
    else
    {
        std::cout << "Error";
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
        //---Draw section---
        window.clear(sf::Color::White);
        window.draw(playerSprite);
        window.display();
    }
}