#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Enemy.h"
#include "Map.h"

int main()
{
    //------Initialization------
    sf::ContextSettings settings; 
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Molive", sf::Style::Default, settings); //Windows settings
    window.setFramerateLimit(400); //Frame limit
    sf::Clock clock;
    Map map;
    Health health;

    Bullet playerBulletPrototype(25, 0.5f, 600.0f, true);
    Bullet enemyBulletPrototype(25, 0.5f, 600.0f, false);

    Spawner playerBulletSpawner(&playerBulletPrototype);
    Spawner enemyBulletSpawner(&enemyBulletPrototype);

    Player player(&playerBulletSpawner);
    Enemy enemy(&enemyBulletSpawner);

    health.initialize();
    player.initialize(health);
    enemy.initialize();

    //------Load------
    health.load();
    map.load();
    enemy.load();
    player.load();
    health.setHealth(player.health);

    //------Game loop------
    while (window.isOpen())
    {
        //Time per frame
        sf::Time deltaTimeTimer = clock.restart();
        float deltaTime = deltaTimeTimer.asMicroseconds() / 1000.0f;

        //------Update loop------
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        sf::Vector2f mousePosition = sf::Vector2f(sf::Mouse::getPosition(window));
        health.update();
        player.update(deltaTime, player.health, mousePosition, enemy, health);
        enemy.update(deltaTime, player.sprite.getPosition(), player, health, mousePosition);

        //------Draw section------
        window.clear(sf::Color::Black);
        map.draw(window);
        enemy.draw(window);
        player.draw(window);
        health.draw(window);
        window.display();
    }
}