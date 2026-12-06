#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace Config {

    namespace Window {
        constexpr unsigned WIDTH     = 1920;
        constexpr unsigned HEIGHT    = 1080;
        const std::string TITLE      = "Mario Clone";
        constexpr unsigned FPS_LIMIT = 60;
    }

    namespace Colors {
        const sf::Color SKY           = sf::Color(135, 206, 235);
        const sf::Color MENU_BG       = sf::Color(20, 20, 40);
        const sf::Color TEXT_NORMAL   = sf::Color(220, 220, 220);
        const sf::Color TEXT_SELECTED = sf::Color(255, 220, 80);
    }

    namespace Fonts {
        const std::string MAIN = "assets/fonts/pixel.ttf";
    }

    namespace Menu {
        constexpr unsigned TITLE_SIZE   = 56;
        constexpr unsigned ITEM_SIZE    = 32;
        constexpr float    ITEM_SPACING = 60.f;
    }

} // namespace Config