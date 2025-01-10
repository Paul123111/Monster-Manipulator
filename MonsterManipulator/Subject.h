#ifndef Subject_h
#define Subject_h

#include <vector>
#include "IObserver.h"
#include <memory>
#include <iostream>

class Subject
{
private:
	std::vector<IObserver*> observers;

public:
	void notify(const int& num);
	void addObserver(IObserver* observer);
	~Subject() {
		int size = observers.size();
		for (auto p : observers) {
			// healthbar deleted by actor - not managed by subject, so it does not have to be deleted here
			//std::cout << &p << std::endl;
			p = nullptr;
		}
	};

//credit https://medium.com/@lokeshbihani99/observer-pattern-in-c-366a1e9226f6
	void removeObserver(IObserver* observer);

};

#endif