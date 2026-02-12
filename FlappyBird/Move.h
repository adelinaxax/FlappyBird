#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Tap {
public:
	Sprite sprite;
	bool vid;
	int time;

	Tap(Texture& image) {
		sprite.setTexture(image);
		sprite.setPosition(120, 200);

		vid = true;
		time = 2000;
	}

	void update() {
		time--;

		if (time < 1000) {

			vid = false;

			if (time == 0) {
				time = 2000;
				vid = true;
			}
		}
	}
};