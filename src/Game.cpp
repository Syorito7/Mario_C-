#include "Game.hpp"
#include "Config.hpp"
#include <iostream>

// Хелпер: преобразует UTF-8 строку в sf::String для корректной кириллицы
static sf::String utf8(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

Game::Game()
    : window(sf::VideoMode({Config::Window::WIDTH, Config::Window::HEIGHT}),
             Config::Window::TITLE)
    , currentState(State::Menu)
    , selectedIndex(0)
    , dt(0.f)
{
    window.setFramerateLimit(Config::Window::FPS_LIMIT);

    if (!font.openFromFile(Config::Fonts::MAIN))
        std::cerr << "Не удалось загрузить шрифт: " << Config::Fonts::MAIN << "\n";

    menuItems = {
        utf8("Играть"),
        utf8("Выход")
    };
}

void Game::run() {
    while (window.isOpen()) {
        dt = clock.restart().asSeconds();
        handleEvents();

        switch (currentState) {
            case State::Menu:
                updateMenu();
                renderMenu();
                break;
            case State::Playing:
                updatePlaying(dt);
                renderPlaying();
                break;
        }
    }
}

// ==================== СОБЫТИЯ ====================

void Game::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (!key) continue;

        if (currentState == State::Menu) {
            using K = sf::Keyboard::Key;

            if (key->code == K::Up)
                selectedIndex = (selectedIndex - 1 + menuItems.size()) % menuItems.size();
            else if (key->code == K::Down)
                selectedIndex = (selectedIndex + 1) % menuItems.size();
            else if (key->code == K::Enter) {
                if (selectedIndex == 0) {
                    player = Player();          // сброс на стартовую позицию
                    currentState = State::Playing;
                } else if (selectedIndex == 1) {
                    window.close();
                }
            }
        }
        else if (currentState == State::Playing) {
            if (key->code == sf::Keyboard::Key::Escape)
                currentState = State::Menu;
        }
    }
}

// ==================== МЕНЮ ====================

void Game::updateMenu() {}

void Game::renderMenu() {
    window.clear(Config::Colors::MENU_BG);

    // Заголовок
    sf::Text title(font, utf8("MARIO CLONE"), Config::Menu::TITLE_SIZE);
    title.setFillColor(Config::Colors::TEXT_SELECTED);
    centerText(title, Config::Window::HEIGHT * 0.25f);
    window.draw(title);

    // Пункты меню
    for (size_t i = 0; i < menuItems.size(); ++i) {
        sf::Text item(font, menuItems[i], Config::Menu::ITEM_SIZE);
        item.setFillColor(
            (int)i == selectedIndex
                ? Config::Colors::TEXT_SELECTED
                : Config::Colors::TEXT_NORMAL
        );

        float y = Config::Window::HEIGHT * 0.5f + i * Config::Menu::ITEM_SPACING;
        centerText(item, y);

        if ((int)i == selectedIndex) {
            sf::Text arrow(font, utf8(">"), Config::Menu::ITEM_SIZE);
            arrow.setFillColor(Config::Colors::TEXT_SELECTED);
            arrow.setPosition({ item.getPosition().x - 40.f, item.getPosition().y });
            window.draw(arrow);
        }

        window.draw(item);
    }

    // Подсказка
    sf::Text hint(font, utf8("Стрелки - выбор, Enter - подтвердить"), 16);
    hint.setFillColor(sf::Color(150, 150, 150));
    centerText(hint, Config::Window::HEIGHT - 50.f);
    window.draw(hint);

    window.display();
}

// ==================== ИГРА ====================

void Game::updatePlaying(float dt) {
    player.update(dt);
}

void Game::renderPlaying() {
    window.clear(Config::Colors::SKY);

    // Земля
    sf::RectangleShape ground(sf::Vector2f(
        Config::Window::WIDTH,
        Config::Window::HEIGHT - Config::World::GROUND_Y
    ));
    ground.setPosition({0.f, Config::World::GROUND_Y});
    ground.setFillColor(Config::Colors::GROUND);
    window.draw(ground);

    // Игрок
    player.draw(window);

    // Подсказка
    sf::Text hint(font, utf8("<- -> A D - бег, Space - прыжок, Esc - меню"), 16);
    hint.setFillColor(sf::Color(40, 40, 40));
    hint.setPosition({10.f, 10.f});
    window.draw(hint);

    window.display();
}

// ==================== ХЕЛПЕР ====================

void Game::centerText(sf::Text& text, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition({
        (Config::Window::WIDTH - bounds.size.x) / 2.f - bounds.position.x,
        y - bounds.position.y
    });
}