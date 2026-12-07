#include "Entity.hpp"
#include "Config.hpp"

Entity::Entity(sf::Vector2f pos, sf::Vector2f sz)
    : position(pos), size(sz), velocity(0.f, 0.f)
{
    shape.setSize(size);
    shape.setPosition(position);
    shape.setFillColor(Config::Colors::PLAYER);
}

void Entity::setPosition(sf::Vector2f pos) {
    position = pos;
    shape.setPosition(pos);
}

void Entity::update(float /*dt*/) {}

void Entity::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

void Entity::applyGravity(float dt) {
    velocity.y += Config::Physics::GRAVITY * dt;
    if (velocity.y > Config::Physics::MAX_FALL_SPEED)
        velocity.y = Config::Physics::MAX_FALL_SPEED;
}