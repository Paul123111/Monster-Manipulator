#ifndef Entity_h
#define Entity_h

#include <vector>
#include "../components/IComponent.h"
#include <string>

// unused
class Entity
{
public:
	Entity(std::string name) {
		m_Name = name;
	};
	~Entity() {};
	
	std::vector<IComponent> getComponents() { return m_Components; };

	void SetPosition(int x, int y) {
		m_X = x;
		m_Y = y;
		
	};


private:
	std::string m_Name;
	std::vector<IComponent> m_Components;

	float m_X = 0;
	float m_Y = 0;

};

#endif