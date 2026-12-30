#include <iostream>
#include <string>
#include "Grafo.h"

using namespace std;

int main(void){

	const string filename = "inputday5.txt";
	Grafo grafo;

	try{
		grafo.leer_fichero(filename);

		cout << "Numeros distintos alcanzados: " << grafo.size() << endl;
		cout << "La suma parte 1 es: " << grafo.resultado_parte1() << endl;
		cout << "La suma parte 2 es: " << grafo.resultado_parte2() << endl;
	}catch(const exception& e){

		cerr << "Error: " << e.what() << endl;
		return 1;
	}

	return 0;
}
