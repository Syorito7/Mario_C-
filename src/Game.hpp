#pragma once
#include <SFML/Graphics.hpp>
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

    std::vector<sf::String> menuItems;   // ← было std::vector<std::string>
    int selectedIndex;

    sf::Clock clock;
    float dt;
};