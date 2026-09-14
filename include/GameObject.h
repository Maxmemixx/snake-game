#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <vector>


//Abstract class. Base class for all GameObjects. 
class GameObject
{
private:

public:
	virtual void update() = 0;
	virtual void draw(sf::RenderWindow& window) = 0;
};

#endif



