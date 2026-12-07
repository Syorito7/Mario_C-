#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace Config {

    namespace Window {
        constexpr unsigned WIDTH     = 800;
        constexpr unsigned HEIGHT    = 600;
        const std::string TITLE      = "Mario Clone";
        constexpr unsigned FPS_LIMIT = 60;
    }

    namespace Colors {
        const sf::Color SKY           = sf::Color(135, 206, 235);
        const sf::Color MENU_BG       = sf::Color(20, 20, 40);
        const sf::Color TEXT_NORMAL   = sf::Color(220, 220, 220);
        const sf::Color TEXT_SELECTED = sf::Color(255, 220, 80);
        const sf::Color PLAYER        = sf::Color::Red;
        const sf::Color GROUND        = sf::Color(80, 160, 80);
    }

    namespace Fonts {
        const std::string MAIN = "assets/fonts/pixel.ttf";
    }

    namespace Menu {
        constexpr unsigned TITLE_SIZE   = 56;
        constexpr unsigned ITEM_SIZE    = 32;
        constexpr float    ITEM_SPACING = 60.f;
    }

    // ==== ФИЗИКА (в пикселях и секундах) ====
    namespace Physics {
        constexpr float GRAVITY        = 2000.f;   // px/s²
        constexpr float MAX_FALL_SPEED = 1400.f;   // px/s
        constexpr float MOVE_SPEED     = 320.f;    // px/s
        constexpr float JUMP_POWER     = -800.f;   // px/s (минус — вверх)
    }

    // ==== ИГРОК ====
    namespace Player {
        constexpr float WIDTH   = 40.f;
        constexpr float HEIGHT  = 60.f;
        constexpr float START_X = 100.f;
        constexpr float START_Y = 400.f;
    }

    // ==== МИР ====
    namespace World {
        constexpr float GROUND_Y = 550.f;
    }

} // namespace Config