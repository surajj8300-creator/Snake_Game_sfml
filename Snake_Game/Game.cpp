#include "Game.h"
#include"MainMenu.h"


Game::Game()
{
    m_Context = std::make_shared<Context>();
    sf::ContextSettings setting;
    setting.antiAliasingLevel = 8;
	m_Context->m_window->create(sf::VideoMode({ 640, 352 }), "Snake Game", sf::Style::Default, sf::State::Windowed, setting);
    m_Context->m_states->Add(std::make_unique<MainMenu>(m_Context));
    m_Context->m_window->setFramerateLimit(60);
}

Game::~Game()
{

}

void Game::Run()
{
    sf::Clock clock;
    sf::Time TimeSinceLastFrame = sf::Time::Zero;

    while (m_Context->m_window->isOpen())
    {
        sf::Time deltaTime = clock.restart();
        TimeSinceLastFrame += deltaTime;

        m_Context->m_states->ProcessStateChange();
        m_Context->m_states->GetCurrent()->ProcessInput();

        while (TimeSinceLastFrame>TIME_PER_FRAME)
        {
            TimeSinceLastFrame -= TIME_PER_FRAME;
            m_Context->m_states->GetCurrent()->Update(TIME_PER_FRAME);
        }

        m_Context->m_states->GetCurrent()->Draw();

    }
}