#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Enemy.h"
#include "Map.h"
#include "Health.h"
#include <iostream>

int main()
{
    //------Initialization------
    sf::ContextSettings settings;
    settings.antialiasingLevel = 15; 
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Molive", sf::Style::Default, settings); //Windows settings
    window.setFramerateLimit(400); //Frame limit
    sf::Clock clock;
    Map map;
    Health health;
    Player player;
    Enemy enemy;

    player.initialize();
    enemy.initialize();

    //------Load------
    health.load();
    map.load();
    enemy.load();
    player.load();

    //------Game loop------
    while (window.isOpen())
    {
        //Time per frame
        sf::Time deltaTimeTimer = clock.restart();
        float deltaTime = deltaTimeTimer.asMicroseconds() / 1000.0;
        //------Update loop------
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        health.update();
        enemy.update(deltaTime);
        player.update(enemy, deltaTime);

        //------Draw section------
        window.clear(sf::Color::Black);
        map.draw(window);
        player.draw(window);
        enemy.draw(window);
        health.draw(window);
        window.display();
    }
}