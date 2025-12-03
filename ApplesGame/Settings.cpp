#include "Settings.h"
#include "Game.h"
#include <iostream>
#include <limits>

namespace ApplesGame
{
	void SwitchOnOff(Game& game)
	{
		std::cout << "=== Settings Configuration Started ===" << std::endl;
		int OnOff = -1;
		
		// Запрос настройки Infinite Apples Mode с проверкой ввода
		while (true)
		{
			std::cout << "switch on / off Infinite Apples Mode (keys 1 or 0)" << std::endl;
			std::cin >> OnOff;
			
			if (!std::cin)
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "Incorrect keys!" << std::endl;
				continue;
			}
			
			if (OnOff < 0 || OnOff > 1)
			{
				std::cout << "Incorrect keys!" << std::endl;
				continue;
			}
			
			// Корректный ввод получен, выходим из цикла
			break;
		}
		
		// Устанавливаем бит для Infinite Apples Mode
		if (OnOff == 1)
		{
			game.gameMode |= static_cast<uint32_t>(GameSettingsBits::IsGameInfinite);
		}
		else
		{
			game.gameMode &= ~static_cast<uint32_t>(GameSettingsBits::IsGameInfinite);
		}

		// Запрос настройки Acceleration Player Mode с проверкой ввода
		while (true)
		{
			std::cout << "switch on / off Acceleration Player Mode (keys 1 or 0)" << std::endl;
			std::cin >> OnOff;

			if (!std::cin)
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "Incorrect keys!" << std::endl;
				continue;
			}

			if (OnOff < 0 || OnOff > 1)
			{
				std::cout << "Incorrect keys!" << std::endl;
				continue;
			}

			// Корректный ввод получен, выходим из цикла
			break;
		}

		// Устанавливаем бит для Acceleration Player Mode
		if (OnOff == 1)
		{
			game.gameMode |= static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration);
		}
		else
		{
			game.gameMode &= ~static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration);
		}
		
		std::cout << "Settings configured! Starting game..." << std::endl;
	}
}

