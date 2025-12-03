#include "Game.h"
#include "UI.h"
#include <cassert>



#include <iostream>  // Для ввода-вывода (cin, cout)
#include <limits>    // Для работы с максимальными значениями типов (нужно для очистки потока ввода)
#include <string>    // Для работы со строками (std::string)





namespace ApplesGame
{
	// Функция для генерации случайного индекса
	int GetRandomAppleIndex()
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist(0, static_cast<int>(std::size(NUM_APPLES_OPTIONS)) - 1);
		return dist(gen);
	}
	
	// Случайный индекс для выбора количества яблок
	int randomIndex = GetRandomAppleIndex();
	int NUM_APPLES = NUM_APPLES_OPTIONS[randomIndex];
	
	void ApplyAcceleration(Game& game)
	{
		if (game.gameMode & static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration))
		{
			game.player.speed += ACCELERATION;
		}
	}
	
	// Вспомогательная функция для обработки яблока
	void GameOnOffInfinite(Game& game, Apple& apple)
	{
		if (game.gameMode & static_cast<uint32_t>(GameSettingsBits::IsGameInfinite))
		{
			apple.position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
		}
		else
		{
			// Яблоко исчезает (помечаем как неактивное)
			apple.isActive = false;
		}
	}

	// Сброс игры в начальное состояние
	void RestartGame(Game& game)
	{
		// Пересчитываем случайное количество яблок при каждом рестарте
		randomIndex = GetRandomAppleIndex();
		NUM_APPLES = NUM_APPLES_OPTIONS[randomIndex];
		
		// Изменяем размер вектора яблок под новое количество
		game.apples.resize(NUM_APPLES);
		
		InitPlayer(game.player, game);

		// Инициализация всех яблок на случайных позициях
		for (int i = 0; i < NUM_APPLES; ++i)
		{
			InitApple(game.apples[i], game);
			game.apples[i].isActive = true;  // Активируем все яблоки при рестарте
		}

		// Инициализация всех камней на случайных позициях
		for (int i = 0; i < NUM_STONES; ++i)
		{
			InitStone(game.stones[i], game);
		}

		game.numEatenApples = 0;
		game.gameOver = false;
	}

	// Загрузка всех ресурсов и первичная инициализация игры
	void InitGame(Game& game)
	{
		// Загрузка текстур для игровых объектов
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "Player.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "Apple.png"));
		assert(game.stoneTexture.loadFromFile(RESOURCES_PATH + "Stone.png"));
		assert(game.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));

		// Загрузка звуковых файлов
		assert(game.appleEatSoundBuffer.loadFromFile(RESOURCES_PATH + "AppleEat.wav"));
		assert(game.deathSoundBuffer.loadFromFile(RESOURCES_PATH + "Death.wav"));
		game.appleEatSound.setBuffer(game.appleEatSoundBuffer);
		game.deathSound.setBuffer(game.deathSoundBuffer);

		InitUI(game.uiState, game.font);
		game.apples.resize(NUM_APPLES);
		RestartGame(game);
	}

	// Обновление игровой логики каждый кадр
	void UpdateGame(Game& game, float deltaTime)
	{
		if (!game.gameOver)
		{
			// Обработка ввода для изменения направления движения
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			{
				game.player.direction = PlayerDirection::Right;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			{
				game.player.direction = PlayerDirection::Up;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			{
				game.player.direction = PlayerDirection::Left;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
			{
				game.player.direction = PlayerDirection::Down;
			}

			// Обновление позиции игрока в зависимости от направления
			switch (game.player.direction)
			{
			case PlayerDirection::Right:
			{
				game.player.position.x += game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Up:
			{
				game.player.position.y -= game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Left:
			{
				game.player.position.x -= game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Down:
			{
				game.player.position.y += game.player.speed * deltaTime;
				break;
			}
			}

			// Проверка столкновений с яблоками
			for (int i = 0; i < NUM_APPLES; ++i)
			{
				// Пропускаем неактивные яблоки
				if (!game.apples[i].isActive)
					continue;

				if (IsCirclesCollide(game.player.position, PLAYER_SIZE / 2.f,
					game.apples[i].position, APPLE_SIZE / 2.f))
				{
					GameOnOffInfinite(game, game.apples[i]);        
					ApplyAcceleration(game);					
					++game.numEatenApples;
					game.appleEatSound.play();
				}
			}

			// Проверка столкновений с камнями
			for (int i = 0; i < NUM_STONES; ++i)
			{
				if (IsRectanglesCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE },
					game.stones[i].position, { STONES_SIZE, STONES_SIZE }))
				{
					game.gameOver = true;
					game.deathSound.play();
				}
			}

			// Проверка выхода за границы экрана
			if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f || game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
				game.player.position.y - PLAYER_SIZE / 2.f < 0.f || game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
			{
				game.gameOver = true;
				game.deathSound.play();
			}
		}
		else
		{
			// Возможность перезапуска игры после окончания
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
			{
				RestartGame(game);
			}
		}
		UpdateUI(game.uiState, game, deltaTime);
	}

	// Отрисовка всех игровых объектов
	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		DrawPlayer(game.player, window);
		// Отрисовка всех яблок
		for (int i = 0; i < NUM_APPLES; ++i)
		{
			// Рисуем только активные яблоки
			if (game.apples[i].isActive)
			{
				game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y);
				window.draw(game.apples[i].sprite);
			}
		}

		// Отрисовка всех камней
		for (int i = 0; i < NUM_STONES; ++i)
		{
			game.stones[i].sprite.setPosition(game.stones[i].position.x, game.stones[i].position.y);
			window.draw(game.stones[i].sprite);
		}
		DrawUI(game.uiState, window);
	}

	void DeinializeGame(Game& game)
	{
	}
}