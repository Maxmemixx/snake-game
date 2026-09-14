#ifndef FOOD_H
#define FOOD_H

#include "GameObject.h"
#include <random>

class Food : public GameObject
{
private:
	sf::RectangleShape shape;
	sf::Vector2f position;
	sf::Vector2f size;

public:
	Food();
	virtual void update() override;
	virtual void draw(sf::RenderWindow& window) override;
	sf::Vector2f getPosition() const;
	void setPosition(const sf::Vector2f& newPosition);
};

#endif

