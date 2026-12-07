#include "Player.hpp"
#include "Config.hpp"
#include <SFML/Window/Keyboard.hpp>

Player::Player()
    : Entity(
        sf::Vector2f(Config::Player::START_X, Config::Player::START_Y),
        sf::Vector2f(Config::Player::WIDTH,    Config::Player::HEIGHT))
{
    shape.setFillColor(Config::Colors::PLAYER);
}

void Player::update(float dt) {
    handleInput();
    applyPhysics(dt);
    collideWithWorld();
}

void Player::handleInput() {
    using K = sf::Keyboard::Key;

    float dir = 0.f;
    if (sf::Keyboard::isKeyPressed(K::Left)  || sf::Keyboard::isKeyPressed(K::A)) dir -= 1.f;
    if (sf::Keyboard::isKeyPressed(K::Right) || sf::Keyboard::isKeyPressed(K::D)) dir += 1.f;

    velocity.x = dir * Config::Physics::MOVE_SPEED;

    if ((sf::Keyboard::isKeyPressed(K::Space) ||
         sf::Keyboard::isKeyPressed(K::Up)    ||
         sf::Keyboard::isKeyPressed(K::W)) && onGround)
    {
        velocity.y = Config::Physics::JUMP_POWER;
        onGround = false;
    }
}

void Player::applyPhysics(float dt) {
    applyGravity(dt);

    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    shape.setPosition(position);
}

void Player::collideWithWorld() {
    float groundLevel = Config::World::GROUND_Y - size.y;

    if (position.y >= groundLevel) {
        position.y = groundLevel;
        velocity.y = 0.f;
        onGround = true;
    } else {
        onGround = false;
    }

    if (position.x < 0.f)
        position.x = 0.f;
    if (position.x + size.x > Config::Window::WIDTH)
        position.x = Config::Window::WIDTH - size.x;

    shape.setPosition(position);
}