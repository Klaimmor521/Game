#pragma once
#include <SFML/Graphics.hpp>
//inline functions make on file.h files!!!
//static allow you to use a functions without declaration object!!!

class MathFunctions
{
public:
    static inline sf::Vector2f normalizeVector(const sf::Vector2f& vector)
    {
        float magnitude = sqrt(vector.x * vector.x + vector.y * vector.y);
        if (magnitude == 0)
            return vector;

        sf::Vector2f normalizedVector;
        normalizedVector.x = vector.x / magnitude;
        normalizedVector.y = vector.y / magnitude;

        return normalizedVector;
    } 

    static inline bool checkCollisions(sf::FloatRect box1, sf::FloatRect box2)
    {
        //right edge = left + width
        //bottom edge = top + height
        if (box1.left + box1.width > box2.left &&
            box1.left < box2.left + box2.width &&
            box2.top + box2.height > box1.top &&
            box1.top + box1.height > box2.top)
            return true;
        else
            return false;
    }
};