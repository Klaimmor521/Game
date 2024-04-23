#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Enemy.h"

int main()
{
    //------Initialization------
    sf::ContextSettings settings;
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Molive", sf::Style::Default, settings); //Windows settings
    Player player;
    Enemy enemy;
    player.initialize();
    enemy.initialize();

    //------Load------
    //###Enemy###
    enemy.load();
    //###Player###
    player.load();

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
        enemy.update();
        player.update(enemy);

        //------Draw section------
        window.clear(sf::Color::Black);
        player.draw(window);
        enemy.draw(window);
        window.display();
    }
}