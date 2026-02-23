#pragma once

#include<SFML/Graphics.hpp>
#include<memory>

#include"StateMan.h"
#include"AssetMan.h"

enum AssetID
{
	MAIN_FONTS = 0,
	GRASS,
	WALL,
	FOOD,
	SNAKE
};

struct Context
{
	std::unique_ptr<Engine::AssetMan>m_assets;
	std::unique_ptr<Engine::StateMan>m_states;
	std::unique_ptr<sf::RenderWindow>m_window;

	Context()
	{
		m_assets = std::make_unique<Engine::AssetMan>();
		m_states = std::make_unique<Engine::StateMan>();
		m_window = std::make_unique<sf::RenderWindow>();
	}

};

class Game
{
private:
	std::shared_ptr<Context>m_Context;
	const sf::Time TIME_PER_FRAME = sf::seconds(1.f / 60.f);

public:
	Game();
	~Game();

	void Run();
};
