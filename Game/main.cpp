#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "Map.h"
#include "Health.h"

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
    std::vector<BulletInstance> bullets;
    Bullet bulletB;

    bulletB.initialize();
    health.initialize();
    player.initialize(health);
    enemy.initialize();

    //------Load------
    bulletB.load();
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
        float deltaTime = deltaTimeTimer.asMicroseconds() / 1000.0;
        //------Update loop------
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        sf::Vector2f mousePosition = sf::Vector2f(sf::Mouse::getPosition(window));
        health.update();
        player.update(enemy, deltaTime, health, mousePosition);
        enemy.update(deltaTime, player.sprite.getPosition(), bullets, player, health);
        bulletB.update(enemy, player, deltaTime, mousePosition);

        //------Draw section------
        window.clear(sf::Color::Black);
        map.draw(window);
        bulletB.draw(window);
        player.draw(window);
        enemy.draw(window);
        for (auto& bullet : bullets)
        {
            bullet.sprite.move(bullet.direction * bulletB.BULLETSPEED * deltaTime);
            window.draw(bullet.sprite);
        }
        health.draw(window);
        window.display();
    }
}