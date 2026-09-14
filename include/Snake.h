#ifndef SNAKE_H
#define SNAKE_H

#include <vector>
#include "SnakeSegment.h"
#include "Direction.h"
#include <iostream>
#include "GameObject.h"

class Snake : public GameObject
{
private:
    std::vector<SnakeSegment> body;
    Direction direction;
    bool hasMoved;
    double moves;

public:
    Snake();
    virtual void update() override;
    virtual void draw(sf::RenderWindow& window) override;
    void grow();
    bool isSnakeCollidingWithItself();
    void reset();
    SnakeSegment& getBodyPart(size_t index);
    sf::Vector2f getHeadPosition() const;
    size_t getSize() const;
    Direction getDirection() const;
    void setDirection(Direction newDirection);
};

#endif
