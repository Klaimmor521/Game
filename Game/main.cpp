#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    //------Initialization------
    sf::ContextSettings settings;
    settings.antialiasingLevel = 10; //Smooth edges for objects
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Molive", sf::Style::Default, settings); //Windows settings

    //------Load------
    //###Enemy###
    sf::Texture atomTexture;
    sf::Sprite atomSprite;
    atomSprite.scale(sf::Vector2f(2.6, 2.6));

    if (atomTexture.loadFromFile("Assets/Textures/Characters/AtomWithElectrons.png"))
        atomSprite.setTexture(atomTexture);

    atomSprite.setPosition(sf::Vector2f(195, 200));

    //###Player###
    sf::Texture playerTexture; //Just image(texture)
    sf::Sprite playerSprite; //Sprite
    playerSprite.scale(sf::Vector2f(3, 3)); //Scale Molecule

    if (playerTexture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
        playerSprite.setTexture(playerTexture);

    playerSprite.setPosition(sf::Vector2f(195, 200)); //Default position for Molecule

    //------Game loop------
    while (window.isOpen())
    {
        //------Update loop------
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        //Player move
        sf::Vector2f position = playerSprite.getPosition(); //Get current player position
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            playerSprite.setPosition(position + sf::Vector2f(0.1f, 0.0f));//Set position where we add to vector value

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            playerSprite.setPosition(position + sf::Vector2f(-0.1f, 0.0f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, -0.1f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, 0.1f));

        //------Draw section------
        window.clear(sf::Color::Black);
        window.draw(atomSprite);
        window.draw(playerSprite);
        window.display();
    }
}