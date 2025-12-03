#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "Constants.h"
#include "Math.h"
#include "Player.h"
#include "Apple.h"
#include "Stone.h"
#include "UI.h"
#include "Settings.h"
#include <vector>


namespace ApplesGame
{
	// Основная структура игры, содержащая все игровые объекты и ресурсы
	struct Game
	{

		Player player;
		std::vector<Apple> apples;	
		Stone stones[NUM_STONES];

		UIState uiState;
		uint32_t gameMode = 0;
		int numEatenApples = 0;
		bool gameOver = false;

		// Ресурсы для отрисовки и звуков
		sf::Font font;
		sf::Texture stoneTexture;
		sf::Texture appleTexture;
		sf::Texture playerTexture;
		sf::SoundBuffer appleEatSoundBuffer;
		sf::SoundBuffer deathSoundBuffer;
		sf::Sound appleEatSound;
		sf::Sound deathSound;
	};

	int GetRandomAppleIndex();
	void RestartGame(Game& game);
	void InitGame(Game& game);
	void UpdateGame(Game& game, float deltaTime);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void ApplyAcceleration(Game& game);
	void GameOnOffInfinite(Game& game, Apple& apple);
	void DeinializeGame(Game& game);
}