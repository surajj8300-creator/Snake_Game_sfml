#include "GameOver.h"
#include"Game.h"
#include"GamePlay.h"


GameOver::GameOver(std::shared_ptr<Context>& context)
	:m_Context(context), m_isRetryButtonSelected(true), m_isRetryButtonPressed(false)
	, m_isExitButtonSelected(false), m_isExitButtonPressed(false)
{

}

GameOver::~GameOver()
{

}

void GameOver::Init()
{
	
	//Title
	m_gameOverTitle = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_gameOverTitle->setString("Game Over");
	auto bounds = m_gameOverTitle->getLocalBounds();
	auto windowSize = m_Context->m_window->getSize();

	m_gameOverTitle->setOrigin(
		sf::Vector2f(
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f
		)
	);

	m_gameOverTitle->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f - 150
		});

	//Retry Button
	m_retryButton = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_retryButton->setString("Retry");
	auto bounds1 = m_retryButton->getLocalBounds();

	m_retryButton->setOrigin(
		sf::Vector2f(
			bounds1.position.x + bounds1.size.x / 2.f,
			bounds1.position.y + bounds1.size.y / 2.f
		)
	);

	m_retryButton->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f - 25
		});
	m_retryButton->setCharacterSize(20);

	//Exit Button
	m_exitButton = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_exitButton->setString("Exit");
	auto bounds2 = m_exitButton->getLocalBounds();

	m_exitButton->setOrigin(
		sf::Vector2f(
			bounds2.position.x + bounds2.size.x / 2.f,
			bounds2.position.y + bounds2.size.y / 2.f
		)
	);

	m_exitButton->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f + 25
		});
	m_exitButton->setCharacterSize(20);
}

void GameOver::ProcessInput()
{
	while (const std::optional event = m_Context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_Context->m_window->close();
		}
		else if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
		{
			switch (keyEvent->code)
			{
			case sf::Keyboard::Key::Up:
			{
				if (!m_isRetryButtonSelected)
				{
					m_isRetryButtonSelected = true;
					m_isExitButtonSelected = false;
				}
				break;
			}
			case sf::Keyboard::Key::Down:
			{
				if (!m_isExitButtonSelected)
				{
					m_isRetryButtonSelected = false;
					m_isExitButtonSelected = true;
				}
				break;
			}
			case sf::Keyboard::Key::Enter:
			{

				if (m_isRetryButtonSelected)
				{
					m_isRetryButtonPressed = true;
				}
				else if (m_isExitButtonSelected)
				{
					m_isExitButtonPressed = true;
				}
				break;
			}

			default:
				break;
			}

		}
	}
}

void GameOver::Update(sf::Time deltaTime)
{
	if (m_isRetryButtonSelected)
	{
		m_retryButton->setFillColor(sf::Color::Black);
		m_exitButton->setFillColor(sf::Color::White);
	}
	else
	{
		m_exitButton->setFillColor(sf::Color::Black);
		m_retryButton->setFillColor(sf::Color::White);
	}

	if (m_isRetryButtonPressed)
	{
		m_Context->m_states->Add(std::make_unique<GamePlay>(m_Context), true);
		m_isRetryButtonPressed = false;
	}
	else if (m_isExitButtonPressed)
	{
		m_Context->m_window->close();
	}
}

void GameOver::Draw()
{
	m_Context->m_window->clear(sf::Color::Blue);
	m_Context->m_window->draw(*m_gameOverTitle);
	m_Context->m_window->draw(*m_retryButton);
	m_Context->m_window->draw(*m_exitButton);
	m_Context->m_window->display();
}