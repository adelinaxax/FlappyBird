#pragma once

#include <SFML/Graphics.hpp>
#include <time.h>

using namespace sf;

class Pipe {
public:
	Sprite sprite[2];
	int y;
	float dx;
	FloatRect rect;

	Pipe(Texture& image) {
		for (int i = 0; i < 2; i++)
		{
			sprite[i].setTexture(image);
			sprite[i].setScale(1.8, 1.8);
		}
		sprite[1].setTextureRect(IntRect(0, 415, 45, -415));

		dx = 0;
		Coordinates();
	}

	void update(bool over) {
		if(!over)
		rect.left += dx;

		if (rect.left < -100)
			Coordinates();

		for (int i = 0; i < 2; i++)
			sprite[i].setPosition(rect.left, rect.top - 950 * i);
	}

	void Coordinates() {
		srand(time(0));

		y = rand() % 5;

		rect.left = 500;
		rect.top = 250 + 60 * y;
	}
};
