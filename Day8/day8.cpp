#include <iostream>

#include "Arbol.h"

using namespace std;

int main(void){
	const string filename = "day8.txt";
	Arbol arbol;
	try{
		arbol.leer_fichero(filename);
		cout << "La password es: " << arbol.password() << endl;
	}catch(const exception& e){
		cerr << "Error: " << e.what() << endl;


		return 1;
	}




	return 0;
}


