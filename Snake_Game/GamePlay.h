#pragma once

#include<memory>
#include<SFML/Graphics.hpp>

#include"State.h" 
#include"Game.h"
#include"Snake.h"

class GamePlay : public Engine::State
{
private:
	std::shared_ptr<Context>m_Context;
	std::unique_ptr<sf::Sprite>m_grass;
	std::unique_ptr<sf::Sprite>m_food;
	std::vector<sf::Sprite>m_walls;
	Snake m_snake;
	bool m_isPaused;

	std::unique_ptr < sf::Text>m_ScoreText;
	int m_score;

	sf::Vector2f m_snakeDirection;
	sf::Time m_elapsedTime;


public:
	GamePlay(std::shared_ptr<Context>Context);
	~GamePlay();

	 void Init(); 
	 void ProcessInput(); 
	 void Update(sf::Time deltaTime); 
	 void Draw();

	 void Pause();
	 void Start();
};

