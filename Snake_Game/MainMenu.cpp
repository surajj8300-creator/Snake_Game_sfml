#include "MainMenu.h"
#include"Game.h"
#include"GamePlay.h"



MainMenu::MainMenu(std::shared_ptr<Context> &context)
	:m_Context(context),m_isPlayButtonSelected(true),m_isPlayButtonPressed(false)
	,m_isExitButtonSelected(false),m_isExitButtonPressed(false)
{

}

MainMenu::~MainMenu()
{

}

void MainMenu::Init()
{
	
	m_Context->m_assets->AddFont(MAIN_FONTS,"Assets/Fonts/Pacifico-Regular.ttf");
	

    //Title
	m_gameTitle = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_gameTitle->setString("Snake Game");
	auto bounds = m_gameTitle->getLocalBounds();
	auto windowSize = m_Context->m_window->getSize();

	m_gameTitle->setOrigin(
		sf::Vector2f(
			bounds.position.x + bounds.size.x / 2.f ,
			bounds.position.y + bounds.size.y / 2.f 
		)
	);

	m_gameTitle->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f - 150
		});
   
	//Play Button
	m_playButton = std::make_unique<sf::Text>(m_Context->m_assets->GetFont(MAIN_FONTS));
	m_playButton->setString("Play");
	auto bounds1 = m_playButton->getLocalBounds();

	m_playButton->setOrigin(
		sf::Vector2f(
			bounds1.position.x + bounds1.size.x / 2.f,
			bounds1.position.y + bounds1.size.y / 2.f 
		)
	);

	m_playButton->setPosition({
		windowSize.x / 2.f,
		windowSize.y / 2.f - 25
		});
	m_playButton->setCharacterSize(20);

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

void MainMenu::ProcessInput()
{
	while (const std::optional event = m_Context->m_window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_Context->m_window->close();
		}
		else if (event->is<sf::Event::Resized>())
		{
			auto size = event->getIf<sf::Event::Resized>()->size;

			sf::FloatRect visibleArea({ 0.f, 0.f },
			  { static_cast<float>(size.x),
					static_cast<float>(size.y)});

			m_Context->m_window->setView(sf::View(visibleArea));
		}
		else if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
		{ 
			switch (keyEvent->code)
			{
			case sf::Keyboard::Key::Up:
			{
				if (!m_isPlayButtonSelected)
				{
					m_isPlayButtonSelected = true;
					m_isExitButtonSelected = false;
			    }
				break;
			}
			case sf::Keyboard::Key::Down:
			{
				if (!m_isExitButtonSelected)
				{
					m_isPlayButtonSelected = false;
					m_isExitButtonSelected = true;
				}
				break;
			}
			case sf::Keyboard::Key::Enter:
			{
				
				if (m_isPlayButtonSelected)
				{
					m_isPlayButtonPressed = true;
				}
				else if(m_isExitButtonSelected)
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

void MainMenu::Update(sf::Time deltaTime)
{
	if (m_isPlayButtonSelected)
	{
		m_playButton->setFillColor(sf::Color::Black);
		m_exitButton->setFillColor(sf::Color::White);
	}
	else
	{
		m_exitButton->setFillColor(sf::Color::Black);
		m_playButton->setFillColor(sf::Color::White);
	}

	if (m_isPlayButtonPressed)
	{
		m_Context->m_states->Add(std::make_unique<GamePlay>(m_Context), true);
		m_isPlayButtonPressed = false;
	}
	else if(m_isExitButtonPressed)
	{
		m_Context->m_window->close();
	}
}

void MainMenu::Draw()
{
	m_Context->m_window->clear(sf::Color::Blue);
	m_Context->m_window->draw(*m_gameTitle);
	m_Context->m_window->draw(*m_playButton);
	m_Context->m_window->draw(*m_exitButton);
	m_Context->m_window->display();
}
