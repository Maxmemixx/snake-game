#include "Snake.h"

Snake::Snake()
{
    direction = Direction::RIGHT;
    hasMoved = false;
    moves = 0;

    //Initializes the snake with 3 SnakeSegments.
    for (int i = 0; i < 3; ++i)
    {
        SnakeSegment part; //Creates a new SnakeSegment object
        sf::Vector2f position(150 + i * 50, 100); // Creates an sf::Vector2f object with the desired position
        part.setPosition(position); //Sets the starting position
        body.push_back(part); //Adds the SnakeSegment object to the body vector
    }
}

void Snake::update()
{
    sf::Vector2f headPosition = getHeadPosition();
    sf::Vector2f newHeadPosition;

    switch (direction)
    {
    case Direction::UP:
        newHeadPosition = headPosition + sf::Vector2f(0, -50.0f);
        break;
    case Direction::DOWN:
        newHeadPosition = headPosition + sf::Vector2f(0, 50.0f);
        break;
    case Direction::LEFT:
        newHeadPosition = headPosition + sf::Vector2f(-50.0f, 0);
        break;
    case Direction::RIGHT:
        newHeadPosition = headPosition + sf::Vector2f(50.0f, 0);
        break;
    }

    //Creates a new SnakeSegment object for the new head
    SnakeSegment newHead;
    newHead.setPosition(newHeadPosition);

    //Inserts the new head at the beginning of the body vector
    body.insert(body.begin(), newHead);

    //Removes the last body part so the snake does not grow indefinitely
    body.pop_back();

    //Increases the moves variable every time the snake moves up to 4
    if (moves <= 3)
    {
        moves++;
    }

    //Sets the bool hasMoved to true once moves is more than 3
    if (moves > 3)
    {
        hasMoved = true;
    }
}

//Draws the snake
void Snake::draw(sf::RenderWindow& window)
{
    // Loops through the vector of SnakeSegments and draws them.
    for (size_t i = 0; i < body.size(); ++i)
    {
        body[i].draw(window);
    }
}

void Snake::grow()
{
    //Creates a new SnakeSegment object for the new segment
    SnakeSegment newSegment;

    //Vector2f variable that is set to the position of the SnakeSegment
    sf::Vector2f lastSegmentPosition = body.back().getPosition();

    //Sets the new segment to the last position.
    newSegment.setPosition(lastSegmentPosition); 

    //Adds the new segment to the end of the body
    body.push_back(newSegment);
}

bool Snake::isSnakeCollidingWithItself()
{
    //Get the position of the head
    sf::Vector2f headPosition = getHeadPosition();

    if (hasMoved == true)
    {
        //Iterate through the body segments
        for (size_t i = 1; i < body.size(); ++i)
        {
            if (body[i].getPosition() == headPosition)
            {
                //If any segment's position matches the head's position, return true
                return true;
            }
        }
    }
    return false;
}

void Snake::reset()
{
    direction = Direction::RIGHT;
    hasMoved = false;
    moves = 0;

    //Clears the current body of the snake
    body.clear();

    //Re-Initialize the snake with 3 body parts.
    for (int i = 0; i < 3; ++i)
    {
        SnakeSegment part; //Creates a new SnakeSegment object
        sf::Vector2f position(150 + i * 50, 100); // Creates an sf::Vector2f object with the desired position
        part.setPosition(position); //Sets the starting position
        body.push_back(part); //Adds the SnakeSegment object to the body vector
    }
}

Direction Snake::getDirection() const
{
    return direction;
}

void Snake::setDirection(Direction newDirection)
{
    direction = newDirection;
}

sf::Vector2f Snake::getHeadPosition() const
{
    //Checks if the body vector is not empty
    if (!body.empty()) 
    {
        return body.front().getPosition(); //Return the position of the first SnakeSegment (the head)
    }
    else
    {
        std::cout << "Snakes body is empty. Cannot get head position." << std::endl;
    }
}

size_t Snake::getSize() const
{
    return body.size();
}

SnakeSegment& Snake::getBodyPart(size_t index)
{
    if (index < body.size())
    {
        return body[index];
    }
    else
    {
        throw std::out_of_range("Index out of range");
    }
}
