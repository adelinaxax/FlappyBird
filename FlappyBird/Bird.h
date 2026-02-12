#include <SFML/Graphics.hpp>
#include <iostream>
using namespace sf;

class Bird {
public:
	float dx, dy;
	FloatRect rect;
	bool onGround;
	Sprite sprite;
	float curFrame;
	bool over;
	bool start;

	Bird(Texture& image) {
		sprite.setTexture(image);
		sprite.setTextureRect(IntRect(0, 0, 38, 25));
		sprite.setScale(1.5, 1.5);

		rect.left = 70;
		rect.top = 200;

		dx = dy = 0;
		curFrame = 0;

		over = 0; 
		start = 0;
		onGround = 0;
	}

	void update(float time) {

		if ((!onGround && !over) && start)  
			dy += 0.0005 * time;

		if (over && start) {
			dy += 0.001 * time;
		}

		rect.top += dy;

		onGround = false;

		if (rect.top > 700) {  
			rect.top = 700;
			dy = 0;
			onGround = true;
		}

		if (!over) {   
		curFrame += 0.005 * time; 

		if (curFrame > 3)
			curFrame -= 3;

		sprite.setTextureRect(IntRect(38 * int(curFrame), 0, 38, 25));
		}

		sprite.setPosition(rect.left, rect.top);
	}
};