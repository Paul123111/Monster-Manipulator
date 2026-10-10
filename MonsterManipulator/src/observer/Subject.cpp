#include "Subject.h"

void Subject::notify(const int& num) {
	for (int i = 0; i < observers.size(); i++) {
		observers[i]->onNotify(num);
	}
}

void Subject::addObserver(IObserver* observer) {
	observers.push_back(observer);
}

void Subject::removeObserver(IObserver* observer) {
	//auto it = find(observers.begin(), observers.end(), observer);
	//if (it != observers.end()) {
	//	observers.erase(it);
	//}
}