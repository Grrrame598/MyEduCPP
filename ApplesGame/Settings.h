#pragma once
#include "SFML/Graphics.hpp"

namespace ApplesGame
{
	struct Game;  // Forward declaration
	
	enum class GameSettingsBits
	{
		IsGameInfinite = 1 << 0,    // 0001
		IsGameWithAcceleration = 1 << 1, // 0010
	};
	
	void SwitchOnOff(Game& game);
}
