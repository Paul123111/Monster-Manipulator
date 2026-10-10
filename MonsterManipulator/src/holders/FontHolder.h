#ifndef FontHolder_h
#define FontHolder_h

#include <SFML/Graphics.hpp>

class FontHolder
{
private:
	static FontHolder* m_s_Instance;
	sf::Font m_Font;

public:
	FontHolder();
	static sf::Font& getFont();

};

#endif

