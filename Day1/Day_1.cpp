#include <iostream>
#include "Contador.h"

using namespace std;

int main(void){
	const string filename = "input_Day1.txt";
	Contador tabla(1009);

	try{
		tabla.leer_fichero(filename);
		cout << "El resultado de los tres numeros mas frecuentes es: " << tabla.resultado_mayor() << endl;
		cout << "El resultado de los tres numeros menos frecuentes es: " << tabla.resultado_menor() << endl;
	}catch(const exception& e){
		cerr << "Error: " << e.what() << endl;
		return 1;
	}

	return 0;
}
