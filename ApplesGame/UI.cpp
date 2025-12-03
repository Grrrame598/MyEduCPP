#include "UI.h"
#include "Game.h"
#include <string>

namespace ApplesGame
{
	// Инициализация пользовательского интерфейса
	void InitUI(UIState& uiState, const sf::Font& font)
	{
		uiState.isGameOverTextVisible = false;
		uiState.gameOverText.setFont(font);
		uiState.gameOverText.setCharacterSize(48);
		uiState.gameOverText.setStyle(sf::Text::Bold);
		uiState.gameOverText.setFillColor(sf::Color::Red);
		uiState.gameOverText.setString("GAME OVER\n press space");
		// Центрирование текста относительно его границ
		sf::FloatRect textRect = uiState.gameOverText.getLocalBounds();
		uiState.gameOverText.setOrigin(textRect.left + textRect.width / 2.0f,
			textRect.top + textRect.height / 2.0f);
	}

	void UpdateUI(UIState& uiState, const struct Game& game, float deltaTime)
	{
		uiState.isGameOverTextVisible = game.gameOver;		
	}

	void DrawUI(UIState& uiState, sf::RenderWindow& window)
	{
		if (uiState.isGameOverTextVisible)
		{
			uiState.gameOverText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
			window.draw(uiState.gameOverText);
		}
	}
}
