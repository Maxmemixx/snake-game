#ifndef SNAKESEGMENT_H
#define SNAKESEGMENT_H

#include <SFML/Graphics.hpp>
#include "GameObject.h"

class SnakeSegment : public GameObject
{
private:
    sf::RectangleShape shape;
public:
    SnakeSegment();
    virtual void update() override;
    virtual void draw(sf::RenderWindow& window) override;
    sf::Vector2f getPosition() const;
    void setPosition(const sf::Vector2f& position);
};

#endif
