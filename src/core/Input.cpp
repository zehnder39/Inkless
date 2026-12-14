#include <SFML/Graphics.hpp>
#include <src/core/Input.hpp>

void InputManager::update(sf::RenderWindow& window)
{
	keyTapped.clear();
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            keyPressedThisFrame.push_back(Binding{ key->code });
            keyTapped.push_back(Binding{ key->code });
        }
        if (const auto* key = event->getIf<sf::Event::KeyReleased>())
        {
            keyPressedThisFrame.remove(Binding{ key->code });
        }
        if (const auto* key = event->getIf<sf::Event::MouseButtonPressed>())
        {
            keyPressedThisFrame.push_back(Binding{ key->button });
            keyTapped.push_back(Binding{ key->button });
        }
        if (const auto* key = event->getIf<sf::Event::MouseButtonReleased>())
        {
            keyPressedThisFrame.remove(Binding{ key->button });
        }
    }
}

bool InputManager::isActionActive(Action action)
{
    Binding key = InputManager::bindings.at(action);
    return find(keyPressedThisFrame.begin(), keyPressedThisFrame.end(), key) != keyPressedThisFrame.end();
}

bool InputManager::isActionTapped(Action action) {
    Binding key = bindings.at(action);
    return find(keyTapped.begin(), keyTapped.end(), key) != keyTapped.end();
}