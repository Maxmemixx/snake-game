#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <iostream>

class Button
{
private:
    sf::Font font;
    sf::Text buttonText;
    sf::Vector2f position;
    std::string text;

public:
    Button(const std::string& text, sf::Vector2f position);
    void draw(sf::RenderWindow& window);
    bool isClicked(const sf::Vector2i& mousePosition);
};

#endif

