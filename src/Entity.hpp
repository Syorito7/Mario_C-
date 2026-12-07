#pragma once
#include <SFML/Graphics.hpp>

class Entity {
public:
    Entity(sf::Vector2f pos, sf::Vector2f size);
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) const;

    sf::Vector2f getPosition() const { return position; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    void setPosition(sf::Vector2f pos);

protected:
    sf::Vector2f position;
    sf::Vector2f size;
    sf::Vector2f velocity;
    sf::RectangleShape shape;

    void applyGravity(float dt);
};