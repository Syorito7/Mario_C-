#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void updateMenu();
    void renderMenu();
    void updatePlaying();
    void renderPlaying();
    void centerText(sf::Text& text, float y);

    enum class State { Menu, Playing };
    State currentState;

    sf::RenderWindow window;
    sf::Font font;

    std::vector<std::string> menuItems;
    int selectedIndex;

    sf::Clock clock;
    float dt;
};