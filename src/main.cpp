#include <iostream>
#include <string>
#include <format>

#include <SFML/Graphics.hpp>

using namespace sf;

String sfUTF8(const std::u8string& str)
{
	return String::fromUtf8(str.begin(), str.end());
}

int main()
{
	RenderWindow window = RenderWindow(VideoMode({1920u, 1080u}), "Timber", Style::Default, State::Fullscreen);
	window.setFramerateLimit(144);

	Texture backgroundTexture("res/graphics/background.png");
	Sprite backgroundSprite(backgroundTexture, IntRect({0u, 0u}, {1920u, 1080u}));

	Texture treeTexture("res/graphics/tree.png");
	Sprite treeSprite(treeTexture);
	treeSprite.setPosition({810, 0});

	Texture beeTexture("res/graphics/bee.png");
	Sprite beeSprite(beeTexture);
	beeSprite.setPosition({0, 800});
	bool beeActive = false;
	float beeSpeed = 0.0f;

	Texture cloudTexture("res/graphics/cloud.png");
	Sprite cloudSprite1(cloudTexture);
	Sprite cloudSprite2(cloudTexture);
	Sprite cloudSprite3(cloudTexture);
	cloudSprite1.setPosition({0, 0});
	cloudSprite2.setPosition({0, 250});
	cloudSprite3.setPosition({0, 500});
	bool cloudActive1 = false;
	bool cloudActive2 = false;
	bool cloudActive3 = false;
	float cloudSpeed1 = 0.0f;
	float cloudSpeed2 = 0.0f;
	float cloudSpeed3 = 0.0f;

	Clock clock;

	RectangleShape timeBar;
	float timeBarStartWidth = 400;
	float timeBarHeight = 80;
	timeBar.setSize({timeBarStartWidth, timeBarHeight});
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition({(1920 / 2) - timeBarStartWidth / 2, 980});

	Time gameTimeTotal;
	float timeRemaining = 6.0f;
	float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

	bool paused = true;

	int score = 0;

	Font font("res/fonts/SouthGhetto.ttf");
	Text messageText(font, U"Нажмите ENTER, чтобы начать играть!", 75);
	Text scoreText(font, U"Счет = 0", 100);
	messageText.setFillColor(Color::White);
	scoreText.setFillColor(Color::White);

	FloatRect textRect = messageText.getLocalBounds();
	messageText.setOrigin({textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f});
	messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});
	scoreText.setPosition({20, 20});

	std::string scoreString;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
			else if (const Event::KeyPressed* keyPressed = event->getIf<Event::KeyPressed>())
			{
				if (keyPressed->scancode == Keyboard::Scancode::Escape)
				{
					window.close();
				}

				if (keyPressed->scancode == Keyboard::Scancode::Enter && paused)
				{
					paused = false;
					score = 0;
					timeRemaining = 6;
				}
			}
		}

		if (!paused)
		{
			Time dt = clock.restart();

			timeRemaining -= dt.asSeconds();
			timeBar.setSize({timeBarWidthPerSecond * timeRemaining, timeBarHeight});

			if (timeRemaining <= 0)
			{
				paused = true;

				messageText.setString(U"ВРЕМЯ ВЫШЛО!");

				FloatRect textRect = messageText.getLocalBounds();
				messageText.setOrigin({textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f});
				messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});
			}

			if (!beeActive)
			{
				srand((int)time(0));
				beeSpeed = (rand() % 200) + 200;

				srand((int)time(0) + 10);
				float height = (rand() % 500) + 500;
				beeSprite.setPosition({2000, height});
				beeActive = true;
			}
			else
			{
				beeSprite.setPosition({beeSprite.getPosition().x - (beeSpeed * dt.asSeconds()), beeSprite.getPosition().y});

				if (beeSprite.getPosition().x < -100)
				{
					beeActive = false;
				}
			}

			if (!cloudActive1)
			{
				srand((int)time(0) * 10);
				cloudSpeed1 = (rand() % 200);

				srand((int)time(0) * 10);
				float height = (rand() % 150);
				cloudSprite1.setPosition({-200, height});
				cloudActive1 = true;
			}
			else
			{
				cloudSprite1.setPosition({cloudSprite1.getPosition().x + (cloudSpeed1 * dt.asSeconds()), cloudSprite1.getPosition().y});

				if (cloudSprite1.getPosition().x > 1920)
				{
					cloudActive1 = false;
				}
			}

			if (!cloudActive2)
			{
				srand((int)time(0) * 20);
				cloudSpeed2 = (rand() % 200);

				srand((int)time(0) * 20);
				float height = (rand() % 300) - 150;
				cloudSprite2.setPosition({-200, height});
				cloudActive2 = true;
			}
			else
			{
				cloudSprite2.setPosition({cloudSprite2.getPosition().x + (cloudSpeed2 * dt.asSeconds()), cloudSprite2.getPosition().y});

				if (cloudSprite2.getPosition().x > 1920)
				{
					cloudActive2 = false;
				}
			}

			if (!cloudActive3)
			{
				srand((int)time(0) * 30);
				cloudSpeed3 = (rand() % 200);

				srand((int)time(0) * 30);
				float height = (rand() % 450) - 150;
				cloudSprite3.setPosition({-200, height});
				cloudActive3 = true;
			}
			else
			{
				cloudSprite3.setPosition({cloudSprite3.getPosition().x + (cloudSpeed3 * dt.asSeconds()), cloudSprite3.getPosition().y});

				if (cloudSprite3.getPosition().x > 1920)
				{
					cloudActive3 = false;
				}
			}

			scoreText.setString(U"Счет = " + std::to_string(score));
		}

		window.clear();

		window.draw(backgroundSprite);

		window.draw(cloudSprite1);
		window.draw(cloudSprite2);
		window.draw(cloudSprite3);

		window.draw(treeSprite);

		window.draw(beeSprite);

		window.draw(scoreText);

		window.draw(timeBar);

		if (paused)
		{
			window.draw(messageText);
		}

		window.display();
	}
}
