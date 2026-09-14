#include "SnakeSegment.h"

SnakeSegment::SnakeSegment()
{
    shape.setSize(sf::Vector2f(50.0f, 50.0f));
    shape.setFillColor(sf::Color::Green);
}

void SnakeSegment::update()
{

}

void SnakeSegment::draw(sf::RenderWindow& window)
{
    window.draw(shape);
}

sf::Vector2f SnakeSegment::getPosition() const
{
    return shape.getPosition();
}

void SnakeSegment::setPosition(const sf::Vector2f& position)
{
    shape.setPosition(position);
}
