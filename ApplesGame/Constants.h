#pragma once
#include <string>
#include <random>
#include <iterator>
namespace ApplesGame
{
	// Константы игры
	const std::string RESOURCES_PATH = "Resources/";
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	const float INITIAL_SPEED = 100.f;
	const float PLAYER_SIZE = 20.f;
	const float ACCELERATION = 20.f;
	const float APPLE_SIZE = 20.f;
	const int NUM_STONES = 3;
	const float STONES_SIZE = 20.f;

	// Опции для количества яблок
	constexpr int NUM_APPLES_OPTIONS[3] = { 20, 30, 40 };
	
	// Случайный индекс и количество яблок (определяются в Game.cpp)
	extern int randomIndex;
	extern int NUM_APPLES;
}