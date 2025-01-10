#include "FontHolder.h"
#include <assert.h>
#include <SFML/Graphics.hpp>

FontHolder* FontHolder::m_s_Instance = nullptr;

FontHolder::FontHolder() {
	assert(m_s_Instance == nullptr);
	m_s_Instance = this;
	m_Font.loadFromFile("fonts/Jersey10-Regular.ttf");
}

sf::Font& FontHolder::getFont() {
	auto& font = m_s_Instance->m_Font;
	return font;
}