#ifndef Text_h
#define Text_h

#include <SFML/Graphics.hpp>
#include <string>
#include "../components/UIComponent.h"

class TextUI : public UIComponent
{
private:
	sf::Text text;

	// text stats
	bool m_Centered;

public:
	TextUI(std::string newText, sf::Color fillColour, int charSize, bool centered, float x, float y);
	TextUI();
	TextUI(const TextUI& textUI);

	void operator=(const TextUI& textUI);

	void setText(std::string newText, sf::Color fillColour, int charSize, bool centered);

	virtual void render(sf::RenderWindow& window) override;

	sf::Text& getText();

};

#endif