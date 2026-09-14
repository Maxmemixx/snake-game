#include "Food.h"

Food::Food() 
{
    //Initializes the shape
    size = sf::Vector2f(50.0f, 50.0f);
    shape.setSize(size);
    shape.setFillColor(sf::Color::Red);
    position = sf::Vector2f(500.0f, 500.0f);
    setPosition(position);
}

void Food::update() 
{
    sf::Vector2u windowSize(1250, 1250);

    std::random_device rd; //Random number device
    std::mt19937 gen(rd()); //Mersenne twister, an algorithm for generating random numbers. 
    std::uniform_int_distribution<> disX(0, windowSize.x - 50); //Generates x values between 0 and and 1200
    std::uniform_int_distribution<> disY(0, windowSize.y - 50); //Generates x values between 0 and and 1200

    int newX = disX(gen); //Creates variable holding generated number between 0 and 1200 for the x-axis
    int newY = disY(gen); //Creates variable holding generated number between 0 and 1200 for the y-axis

    //Ensures that the new x and y positions are multiples of 50. If its not, it won't allign perfectly.
    newX = (newX / 50) * 50;
    newY = (newY / 50) * 50;

    shape.setPosition(newX, newY); //Sets the new position for the food object. 
}

void Food::draw(sf::RenderWindow& window) 
{
    window.draw(shape);
}

sf::Vector2f Food::getPosition() const 
{
    return shape.getPosition();
}

void Food::setPosition(const sf::Vector2f& newPosition) 
{
    position = newPosition;
    shape.setPosition(position);
}
