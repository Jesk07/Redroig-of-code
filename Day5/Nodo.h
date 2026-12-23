#ifndef NODO_H
#define NODO_H

#include <vector>

using namespace std;

class Nodo {
    public:
	long long elem;
	vector<Nodo*> next;

	Nodo(long long elem){
		this->elem = elem;
	}
};

#endif
