#include "Health.h"

void Health::initialize() {}

void Health::setHealth(int health)
{
    healthText.setString("Health: " + std::to_string(health));
}