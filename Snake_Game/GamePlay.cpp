#include "GamePlay.h"
#include"GameOver.h"
#include"PauseGame.h"

#include<stdlib.h>
#include<time.h>

GamePlay::GamePlay(std::shared_ptr<Context>Context) : m_Context(Context),m_snakeDirection({16.f,0.f}),
                                                       m_elapsedTime(sf::Time::Zero)
{
	srand(static_cast<unsigned int>(time(nullptr)));
	m_score = 0;
	m_isPaused = false;
}

GamePlay::~GamePlay()
{

}

void GamePlay::Init()
{

	auto size = m_Context->m_window->getSize();
	int width = static_cast<int>(size.x);
	int height = static_cast<int>(size.y);


	m_Context->m_assets->AddTexture(GRASS,"Assets/Textures/grass.png",true);
	m_Context->m_assets->AddTexture(FOOD,"Assets/Textures/food.png");
	m_Context->m_assets->AddTexture(WALL,"Assets/Textures/wall.png",true);
	m_Context->m_assets->AddTexture(SNAKE,"Assets/Textures/snake.png");

	m_grass = std::make_unique<sf::Sprite>(m_Context->m_assets->GetTexture(GRASS));
	m_grass->setTextureRect(m_Context->m_window->getViewport(m_Context->m_window->getDefaultView()));
	m_food = std::make_unique<sf::Sprite>(m_Context->m_assets->GetTexture(FOOD));
	m_food->setPosition({ static_cast<float>(width / 2) ,static_cast<float>(height/2)});
	m_snake.Init(m_Context->m_assets->GetTexture(SNAKE));

	const sf::Texture& texture = m_Context->m_assets->GetTexture(WALL);
	for (int i = 0; i < 4; i++)
	{
		m_walls.emplace_back(texture);
	}


	m_walls[0].setTextureRect(sf::IntRect({ 0, 0 }, { width, 16 }));
	m_walls[1].setTextureRect(sf::IntRect({ 0, 0 }, { width, 16 }));
	m_walls[1].setPosition({ 0.f, static_cast<float>(height - 16) });

	m_walls[2].setTextureRect(sf::IntRect({ 0, 0 }, { 16, height }));
	m_walls[3].setTextureRect(sf::IntRect({ 0, 0 }, { 16, height }));
	m_walls[3].setPosition({ static_cast<float>(width - 16), 0.f });;

	m_ScoreText = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_ScoreText->setString("Score : " + std::to_string(m_score));
	m_ScoreText->setCharacterSize(15);
}

void GamePlay::ProcessInput()
{
	while (const std::optional event = m_Context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_Context->m_window->close();
		}
		else if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
		{
			sf::Vector2f newDirection = m_snakeDirection;
			switch (keyEvent->code)
			{
			case sf::Keyboard::Key::Up:
			case sf::Keyboard::Key::W:
			{
				newDirection = { 0.f,-16.f };
				break;
			}
			case sf::Keyboard::Key::Down:
			case sf::Keyboard::Key::S:
			{
				newDirection = { 0.f,16.f };
				break;
			}
			case sf::Keyboard::Key::Left:
			case sf::Keyboard::Key::A:
			{
				newDirection = { -16.f,0.f };
				break;
			}
			case sf::Keyboard::Key::Right:
			case sf::Keyboard::Key::D:
			{
				newDirection = { 16.f,0.f };
				break;
			}
			case sf::Keyboard::Key::Escape:
			{
				m_Context->m_states->Add(std::make_unique<PauseGame>(m_Context));
				break;
			}

			default:
				break;
			}

			if (std::abs(m_snakeDirection.x) != std::abs(newDirection.x) || 
				std::abs(m_snakeDirection.y) != std::abs(newDirection.y) )
			{
				m_snakeDirection = newDirection;
			}

		}
	}
}

void GamePlay::Update(sf::Time deltaTime)
{ 	
	if (!m_isPaused)
	{


		m_elapsedTime += deltaTime;
		if (m_elapsedTime.asSeconds() > 0.1)
		{

			for (auto& wall : m_walls)
			{
				if (m_snake.IsOn(wall))
				{
					m_Context->m_states->Add(std::make_unique<GameOver>(m_Context), true);
					break;
				}
			}

			if (m_snake.IsOn(*m_food))
			{
				m_snake.Grow(m_snakeDirection);

				int x = 0, y = 0;

				x = std::clamp<int>(rand() % m_Context->m_window->getSize().x, 16, m_Context->m_window->getSize().x - 2 * 16);
				y = std::clamp<int>(rand() % m_Context->m_window->getSize().y, 16, m_Context->m_window->getSize().y - 2 * 16);

				m_food->setPosition({ static_cast<float>(x), static_cast<float>(y) });
				m_score += 1;
				m_ScoreText->setString("Score : " + std::to_string(m_score));
			}
			else
			{
				m_snake.Move(m_snakeDirection);
			}

			if (m_snake.isSelfIntersecting())
			{
				m_Context->m_states->Add(std::make_unique<GameOver>(m_Context), true);
			}

			m_elapsedTime = sf::Time::Zero;
		}
	}
}



void GamePlay::Draw()
{
	m_Context->m_window->clear();
	m_Context->m_window->draw(*m_grass);
	for (auto& wall : m_walls)
	{
		m_Context->m_window->draw(wall);
	}
	m_Context->m_window->draw(*m_food);
	m_Context->m_window->draw(m_snake);
	m_Context->m_window->draw(*m_ScoreText);
	m_Context->m_window->display();

}
	 
void GamePlay::Pause()
{
	m_isPaused = true;
}

void GamePlay::Start()
{
	m_isPaused = false;
}