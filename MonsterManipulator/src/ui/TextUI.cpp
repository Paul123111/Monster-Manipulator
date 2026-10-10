#include "TextUI.h"
#include "../holders/FontHolder.h"

TextUI::TextUI(std::string newText, sf::Color fillColour, int charSize, bool centered, float x, float y) : 
	UIComponent(x, y), m_Centered(centered) {
	setText(newText, fillColour, charSize, centered);
	text.setPosition(m_Transform);

}

// default constructor
TextUI::TextUI() : UIComponent(0, 0), m_Centered(false) {
	text.setCharacterSize(80);
	text.setFillColor(sf::Color::White);
	text.setString("default");
	text.setPosition(m_Transform);
	text.setFont(FontHolder::getFont());
}

TextUI::TextUI(const TextUI& textUI) {
	setText(textUI.text.getString(), textUI.text.getFillColor(), textUI.text.getCharacterSize(), textUI.m_Centered);
	text.setPosition(textUI.m_Transform);
}

void TextUI::setText(std::string newText, sf::Color fillColour, int charSize, bool centered) {
	text.setFont(FontHolder::getFont());
	text.setCharacterSize(charSize);
	text.setFillColor(fillColour);
	text.setString(newText);
	m_Centered = centered;

	if (m_Centered) {
		// Place in middle of screen
		sf::FloatRect rect = text.getLocalBounds();
		text.setOrigin(rect.left + rect.width / 2.0f, rect.top + rect.height / 2.0f);
	}
}

void TextUI::render(sf::RenderWindow& window) {
	window.draw(text);
}

void TextUI::operator=(const TextUI& textUI) {
	setText(textUI.text.getString(), textUI.text.getFillColor(), textUI.text.getCharacterSize(), textUI.m_Centered);
	text.setPosition(textUI.m_Transform);
}

sf::Text& TextUI::getText() {
	return text;
}