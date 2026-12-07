#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.hpp"

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void updateMenu();
    void renderMenu();
    void updatePlaying(float dt);
    void renderPlaying();
    void centerText(sf::Text& text, float y);

    enum class State { Menu, Playing };
    State currentState;

    sf::RenderWindow window;
    sf::Font font;

    std::vector<sf::String> menuItems;
    int selectedIndex;

    Player player;              // ← добавить

    sf::Clock clock;
    float dt;
};