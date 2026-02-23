#include "PauseGame.h"
#include"Game.h"
#include"GamePlay.h"


PauseGame::PauseGame(std::shared_ptr<Context>& context)
	:m_Context(context)
{

}

PauseGame::~PauseGame()
{

}

void PauseGame::Init()
{
	//Title
	m_PauseGameTitle = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_PauseGameTitle->setString("Pased");
	auto bounds = m_PauseGameTitle->getLocalBounds();
	auto windowSize = m_Context->m_window->getSize();

	m_PauseGameTitle->setOrigin(
		sf::Vector2f(
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f
		)
	);

	m_PauseGameTitle->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f 
		});
}

void PauseGame::ProcessInput()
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
			case sf::Keyboard::Key::Escape:
			{
				m_Context->m_states->PopCurrent();
				break;
			}

			default:
				break;
			}

		}
	}
}

void PauseGame::Update(sf::Time deltaTime)
{

}

void PauseGame::Draw()
{
	
	m_Context->m_window->draw(*m_PauseGameTitle);
	m_Context->m_window->display();
}