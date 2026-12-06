#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(
        sf::VideoMode({1920, 1080}),
        "Mario Clone"
    );
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color(135, 206, 235));
        window.display();
    }

    std::cout << "Игра завершена\n";
    return 0;
}