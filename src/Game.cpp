#include "Game.hpp"
#include "Config.hpp"
#include <iostream>
#include <cstring>   // ← обязательно ДО использования std::strlen

// Хелпер: преобразует UTF-8 строку в sf::String для корректной кириллицы
static sf::String utf8(const char* s) {
    return sf::String::fromUtf8(s, s + std::strlen(s));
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
                updatePlaying();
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
                if (selectedIndex == 0) currentState = State::Playing;
                else if (selectedIndex == 1) window.close();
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

// ==================== ИГРА (пока пусто) ====================

void Game::updatePlaying() {}

void Game::renderPlaying() {
    window.clear(Config::Colors::SKY);

    sf::Text hint(font, utf8("Игровой экран (Esc - в меню)"), 24);
    hint.setFillColor(sf::Color::White);
    centerText(hint, Config::Window::HEIGHT / 2.f);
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