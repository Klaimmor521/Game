#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    //---Initialization---
    sf::ContextSettings settings;
    settings.antialiasingLevel = 10;
    sf::RenderWindow window(sf::VideoMode(900, 700), "Molive", sf::Style::Default, settings);
    sf::CircleShape circle(100.0f);
    sf::RectangleShape rectangle(sf::Vector2f(200, 100));

    circle.setFillColor(sf::Color::Black);
    circle.setPosition(sf::Vector2f(100, 100));
    circle.setOutlineThickness(10.0f);
    circle.setOutlineColor(sf::Color::Cyan);

    rectangle.setFillColor(sf::Color::Red);
    rectangle.setPosition(sf::Vector2f(300.0f, 100.0f));
    rectangle.setOutlineThickness(10.0f);
    rectangle.setOutlineColor(sf::Color::Black);
    //rectangle.setOrigin(rectangle.getSize() / 2.0f);
    //rectangle.setRotation(75);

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
        window.draw(circle);
        window.draw(rectangle);
        window.display();
    }
}