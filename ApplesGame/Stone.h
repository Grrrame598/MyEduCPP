#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	struct Game;

	struct Stone
	{
		Position2D position;
		sf::Sprite sprite;
	};

	void InitStone(Stone& stone, const Game& game);
	void DrawStone(Stone& stone, sf::RenderWindow& window);
}