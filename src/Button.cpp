#include "Button.h"

Button::Button(const std::string& text, sf::Vector2f position)
    : text(text), position(position) {

    if (!font.loadFromFile("Anta-Regular.ttf")) 
    {
        std::cout << "Could not load font: Anta-Regular.ttf" << std::endl;
    }

    buttonText.setFont(font);
    buttonText.setString(text);
    buttonText.setCharacterSize(100);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(position);
}

void Button::draw(sf::RenderWindow& window)
{
    window.draw(buttonText);
}

bool Button::isClicked(const sf::Vector2i& mousePosition)
{
    //Variable that holds the bounds of the button text.
    sf::FloatRect bounds = buttonText.getGlobalBounds(); 

    //bounds.contains() returns true if the given mouse position (x, y) is inside of the rectangle bounds.
    return bounds.contains(mousePosition.x, mousePosition.y);
}
