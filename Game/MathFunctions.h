#pragma once
#include <SFML/Graphics.hpp>
//inline functions make on file.h files!!!
//static allow you to use a functions without declaration object!!!

class MathFunctions
{
public:
    static inline sf::Vector2f normalizeVector(sf::Vector2f& vector)
    {
        float magnitude = sqrt(vector.x * vector.x + vector.y * vector.y);
        if (magnitude == 0)
            return vector;

        sf::Vector2f normalizedVector;
        normalizedVector.x = vector.x / magnitude;
        normalizedVector.y = vector.y / magnitude;

        return normalizedVector;
    } 
};