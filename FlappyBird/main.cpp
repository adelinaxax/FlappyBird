#include <SFML/Graphics.hpp>
#include "Bird.h"
#include "Pipe.h"
#include "Score.h"

const int WEIGHT = 500;
const int HEIGHT = 700;

sf::RenderWindow window(sf::VideoMode(WEIGHT, HEIGHT), "Flappy Bird");

int main()
{
	Clock clock;

	sf::Texture BackgroundTexture;
	sf::Vector2u TextureSize;
	sf::Vector2u WindowSize;
	BackgroundTexture.loadFromFile("Textures/background.jpg");
	TextureSize = BackgroundTexture.getSize();
	WindowSize = window.getSize();           
	float ScaleX = (float)WindowSize.x / TextureSize.x;
	float ScaleY = (float)WindowSize.y / TextureSize.y;     
	sf::Sprite background(BackgroundTexture);
	background.setScale(ScaleX, ScaleY);      


	Texture birdAnim;
	birdAnim.loadFromFile("Textures/bird2.png");
	Bird bird(birdAnim);

	Texture pi;
	pi.loadFromFile("Textures/pipe2.png");
	Pipe pipe(pi);

	Texture go;
	go.loadFromFile("Textures/gameover4.png");
	Sprite gameover(go);
	gameover.setScale(0.5, 0.5);
	gameover.setPosition(-70, 170);

	Texture sc;
	sc.loadFromFile("Textures/score2.png");
	Score score(sc);

	while (window.isOpen())
	{
		float time = clock.getElapsedTime().asMicroseconds();
		clock.restart();
		time = time / 800;

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();

			if (event.type == Event::MouseButtonPressed || event.type == Event::KeyPressed)
				if (event.key.code == Mouse::Left || event.key.code == Keyboard::Space) {
					if (!bird.start) bird.start = 1;

					if (!bird.over && bird.start)
						bird.dy = -0.25;
				}
		}

		if (!bird.over && bird.start) {
			pipe.dx = -0.2;

			if (pipe.rect.left < 0 && score.add) {
				score.c++;
				score.add = false;
			}
			else if (pipe.rect.left > 70)
				score.add = true;

			for (int i = 0; i < 2; i++)
				if ((bird.sprite.getGlobalBounds().intersects(pipe.sprite[i].getGlobalBounds()) || bird.onGround)) {
					bird.over = true;
				}
		}

		bird.update(time);
		pipe.update(bird.over);
		score.update();

		window.clear(Color::White);
		window.draw(background);
		window.draw(bird.sprite);

		for (int i = 0; i < 2; i++)
			window.draw(pipe.sprite[i]);

		for (int i = 0; i < 3; i++)
			if (score.vid[i])
				window.draw(score.sec[i]);

		if (bird.over) {
			window.draw(gameover);
		}
		window.display();
	}
}