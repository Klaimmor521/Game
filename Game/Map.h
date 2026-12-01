#pragma once
#include <SFML/Graphics.hpp>

class Map
{
    private:
        sf::Texture texture;
        sf::Sprite sprite;
    public:
        void load()
        {
            if(texture.loadFromFile("Assets/Textures/Background/Background.png"))
                sprite.setTexture(texture);
        }

        void inline draw(sf::RenderWindow& window)
        {
            window.draw(sprite);
        }
};