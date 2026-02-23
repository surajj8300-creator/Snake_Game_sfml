#pragma once

#include<memory>
#include<SFML/Graphics.hpp>

#include"State.h"
#include"Game.h"

class PauseGame :public Engine::State
{
private:
	std::shared_ptr<Context>m_Context;
	std::unique_ptr < sf::Text>m_PauseGameTitle;
	

public:
	PauseGame(std::shared_ptr<Context>& context);
	~PauseGame();

	void Init() override;
	void ProcessInput() override;
	void Update(sf::Time deltaTime) override;
	void Draw() override;
};





