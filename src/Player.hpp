#pragma once
#include "Entity.hpp"

class Player : public Entity {
public:
    Player();

    void update(float dt) override;
    bool isOnGround() const { return onGround; }

private:
    bool onGround = false;

    void handleInput();
    void applyPhysics(float dt);
    void collideWithWorld();
};