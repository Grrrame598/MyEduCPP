#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <iostream>
#include "Constants.h"
#include "Settings.h"
#include "Game.h"

int main()
{
	using namespace ApplesGame;
	
	std::cout << "=== Game Starting ===" << std::endl;
	
	// Инициализация генератора случайных чисел
	int seed = (int)time(nullptr);
	srand(seed);
	std::cout << "Random seed initialized" << std::endl;

	// Создать объект Game (пока без инициализации)
	std::cout << "Creating Game object..." << std::endl;
	Game game;
	std::cout << "Game object created successfully" << std::endl;
	
	// НАСТРОЙКА МОДОВ через консоль (ДО создания окна!)
	std::cout << "Starting settings configuration..." << std::endl;
	SwitchOnOff(game);
	std::cout << "Settings configuration completed" << std::endl;

	// После настройки модов - создаем окно и инициализируем игру
	std::cout << "Creating SFML window..." << std::endl;
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");
	window.setVisible(true);  // Убедимся, что окно видимо
	window.requestFocus();  // Запросим фокус для окна
	std::cout << "Window created successfully" << std::endl;
	
	std::cout << "Initializing game..." << std::endl;
	InitGame(game);
	std::cout << "Game initialized. Starting game loop..." << std::endl;

	// Инициализация таймера для расчета deltaTime
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// Главный игровой цикл
	while (window.isOpen())
	{
		sf::sleep(sf::milliseconds(16));

		// Расчет времени между кадрами для плавного движения
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;
		// Обработка событий окна
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
			{
				window.close();
				break;
			}
		}

		UpdateGame(game, deltaTime);

		// Отрисовка кадра
		window.clear();
		DrawGame(game, window);
		window.display();
	}

	DeinializeGame(game);

	return 0;
}