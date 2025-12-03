#include "Player.h"
#include "Game.h"

namespace ApplesGame
{
	// Инициализация игрока в центре экрана
	void InitPlayer(Player& player, const Game& game)
	{
		player.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
		player.speed = INITIAL_SPEED;
		player.direction = PlayerDirection::Right;

		// Настройка спрайта игрока
		player.sprite.setTexture(game.playerTexture);
		SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
		SetSpriteRelativeOrigin(player.sprite, 0.5f, 0.5f);
	}

	// Отрисовка игрока с учетом направления движения
	void DrawPlayer(Player& player, sf::RenderWindow& window)
	{
		player.sprite.setPosition(player.position.x, player.position.y);

		// Поворот и отражение спрайта в зависимости от направления
		switch (player.direction)
		{
		case PlayerDirection::Right:
		{
			player.sprite.setRotation(0.f);
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			break;
		}
		case PlayerDirection::Up:
		{
			player.sprite.setRotation(-90.f);
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			break;
		}
		case PlayerDirection::Left:
		{
			player.sprite.setRotation(0.f);
			SetSpriteSize(player.sprite, -PLAYER_SIZE, PLAYER_SIZE);
			break;
		}
		case PlayerDirection::Down:
		{
			player.sprite.setRotation(90.f);
			SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
			break;
		}
		}

		window.draw(player.sprite);
	}
}