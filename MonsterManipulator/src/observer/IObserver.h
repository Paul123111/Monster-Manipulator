#ifndef IObserver_h
#define IObserver_h

// new design pattern - observer
// observes a subject
class IObserver
{
public:
	virtual void onNotify(const int num) = 0;
};

#endif