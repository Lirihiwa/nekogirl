//
// Created by lirihiwa on 16.02.2026.
//

#ifndef NEKOGIRL_WIDGET_H
#define NEKOGIRL_WIDGET_H
#include "SFML/Graphics/RenderWindow.hpp"


class Widget {
public:
    virtual ~Widget() = default;
    virtual void draw(sf::RenderWindow &window) = 0;
    virtual void handle_event(sf::Event &event, sf::RenderWindow &window) = 0;
};


#endif //NEKOGIRL_WIDGET_H