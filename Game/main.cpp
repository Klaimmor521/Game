#include <SFML/Graphics.hpp>
#include <iostream>

inline sf::Vector2f normalizeVector(sf::Vector2f& vector)
{
    float magnitude = sqrt(vector.x* vector.x + vector.y * vector.y);

    sf::Vector2f normalizedVector;

    normalizedVector.x = vector.x / magnitude;
    normalizedVector.y = vector.y / magnitude;

    return normalizedVector;
}

int main()
{
    //------Initialization------
    sf::ContextSettings settings;
    //settings.antialiasingLevel = 10; //Smooth edges for objects
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Molive", sf::Style::Default, settings); //Windows settings
    sf::Cursor cursor;

    //------Load------
    //###Bullet###
    sf::Texture bulletTexture;
    sf::Sprite bulletSprite;
    std::vector<sf::Sprite> bulletsSprite;
    bulletSprite.scale(sf::Vector2f(2.8, 2.8));

    if (bulletTexture.loadFromFile("Assets/Textures/Aim/Pozitron.png"))
        bulletSprite.setTexture(bulletTexture);

    float bulletSpeed = 0.5f;

    //###Enemy###
    sf::Texture atomTexture;
    sf::Sprite atomSprite;
    atomSprite.scale(sf::Vector2f(2.6, 2.6));
    atomSprite.setPosition(sf::Vector2f(500, 500));

    if (atomTexture.loadFromFile("Assets/Textures/Characters/AtomWithElectrons.png"))
        atomSprite.setTexture(atomTexture);

    //###Player###
    sf::Texture playerTexture; //Just image(texture)
    sf::Sprite playerSprite; //Sprite
    playerSprite.scale(sf::Vector2f(3, 3)); //Scale Molecule
    playerSprite.setPosition(sf::Vector2f(850, 450)); //Default position for Molecule

    if (playerTexture.loadFromFile("Assets/Textures/Characters/Molecula.png"))
        playerSprite.setTexture(playerTexture);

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
            playerSprite.setPosition(position + sf::Vector2f(0.1f, 0.0f)); //Set position where we add to vector value

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            playerSprite.setPosition(position + sf::Vector2f(-0.1f, 0.0f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, -0.1f));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            playerSprite.setPosition(position + sf::Vector2f(0.0f, 0.1f));

        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            bulletsSprite.push_back(bulletSprite);
            bulletsSprite[bulletsSprite.size() - 1].setPosition(playerSprite.getPosition());
        }
        for (int i = 0; i < bulletsSprite.size(); i++)
        {
            sf::Vector2f bulletDirection = atomSprite.getPosition() - bulletsSprite[i].getPosition();
            bulletDirection = normalizeVector(bulletDirection);
            bulletsSprite[i].setPosition(bulletsSprite[i].getPosition() + bulletDirection * bulletSpeed);
        }

        //------Draw section------
        window.clear(sf::Color::Black);
        window.draw(atomSprite);
        window.draw(playerSprite);
        for (int i = 0; i < bulletsSprite.size(); i++)
        {
            window.draw(bulletsSprite[i]);
        }
        window.display();
    }
}