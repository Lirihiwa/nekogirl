//
// Created by lirihiwa on 15.02.2026.
//

#ifndef NEKOGIRL_BUTTON_H
#define NEKOGIRL_BUTTON_H
#include <functional>

#include "Widget.h"
#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"
#include "SFML/Window/Event.hpp"


class Button final : public Widget {
private:
    sf::RectangleShape rect;
    sf::Text text;

    std::function<void()> action;

    sf::Color idleColor = sf::Color(70, 70, 70);
    sf::Color hoverColor = sf::Color(100, 100, 100);
    sf::Color activeColor = sf::Color(50, 50, 50);

    bool active = false;

public:
    Button(const float x, const float y,
        const std::string &str, const sf::Font &font,
        const std::function<void()> &callback)
    : action(callback) {
        rect.setPosition(sf::Vector2f(x, y));

        text.setFont(font);
        text.setString(str);
        text.setCharacterSize(16);

        const sf::FloatRect bounds = text.getGlobalBounds();

        rect.setSize({bounds.width + 40, 50});
        rect.setFillColor(idleColor);

        text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
        text.setPosition(sf::Vector2f(x, y) + rect.getSize() / 2.f);
    };

    void draw(sf::RenderWindow &window) override {
        window.draw(rect);
        window.draw(text);
    }

    void handle_event(sf::Event &event, sf::RenderWindow &window) override {
        const auto mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        const bool isHovered = rect.getGlobalBounds().contains(mousePosition);

        if (event.type == sf::Event::MouseMoved) {
            if (isHovered) {
                rect.setFillColor(hoverColor);
            } else {
                active = false;
                rect.setFillColor(idleColor);
            }
        }

        if (active) rect.setFillColor(activeColor);

        if (event.type == sf::Event::MouseButtonPressed && isHovered) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                active = true;
                rect.setFillColor(activeColor);
            }
        }

        if (event.type == sf::Event::MouseButtonReleased && active) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                active = false;
                rect.setFillColor(idleColor);
                action();
            }
        }
    }
};


#endif //NEKOGIRL_BUTTON_H