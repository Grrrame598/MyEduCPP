#pragma once
#include "SFML/Graphics.hpp"

namespace ApplesGame
{
	struct UIState
	{
		bool isGameOverTextVisible = false;

		sf::Text gameOverText;
	};

	void InitUI(UIState& uiState, const sf::Font& font);
	void UpdateUI(UIState& uiState, const struct Game& game, float deltaTime);
	void DrawUI(UIState& uiState, sf::RenderWindow& window);
}
