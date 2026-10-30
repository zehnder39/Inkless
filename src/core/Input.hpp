#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
#include <list>

enum class Action {
	moveLeft,
	moveRight,
	moveUp,
	moveDown,
	escape,
	use,
	attack,
	place,
	openInventory,
	debug,
	zoomOut,
	zoomIn
};

struct Binding {
	std::variant<sf::Keyboard::Key, sf::Mouse::Button> source;
	bool operator==(const Binding&) const = default;
};

class InputManager{
public:
	void update(sf::RenderWindow& window);
	bool isActionActive(Action action);
	bool isActionTapped(Action action);
private:
	std::unordered_map<Action, Binding> bindings = {
		{Action::moveLeft, Binding{sf::Keyboard::Key::Q}},
		{Action::moveRight, Binding{sf::Keyboard::Key::D}},
		{Action::moveUp, Binding{sf::Keyboard::Key::Z}},
		{Action::moveDown, Binding{sf::Keyboard::Key::S}},
		{Action::escape, Binding{sf::Keyboard::Key::Escape}},
		{Action::use, Binding{sf::Keyboard::Key::E}},
		{Action::debug, Binding{sf::Keyboard::Key::T}},
		{Action::openInventory,Binding{sf::Keyboard::Key::Tab}},
		{Action::attack, Binding{sf::Mouse::Button::Left}},
		{Action::place, Binding{sf::Mouse::Button::Right}},
		{Action::zoomOut, Binding{sf::Keyboard::Key::M}},
		{Action::zoomIn, Binding{sf::Keyboard::Key::L}}
	};

	std::list<Binding> keyTapped;
	std::list<Binding> keyPressedThisFrame;
};