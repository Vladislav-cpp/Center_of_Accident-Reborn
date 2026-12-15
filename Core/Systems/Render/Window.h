#pragma once
#include <SFML/Graphics.hpp>

class Window {
public:
	Window(sf::RenderWindow& window) : window(window) {}

public:
	void SetCursor(sf::Cursor& Cursor) {
		window.setMouseCursor(Cursor);
	}

	void SetView(sf::View View) {
		window.setView(View);
	}

	sf::Vector2i GetMousePosition() {
		return sf::Mouse::getPosition(window);
	}

	sf::Vector2u GetSize() {
		return window.getSize();
	}

private:
	sf::RenderWindow& window;
};