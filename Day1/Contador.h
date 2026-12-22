//hemos adaptado la versión de antes y hemos construído una clase Contador para facilitar la funcionalidad de contar los números y calcular el resultado mayor y menor.Utiliza una tabla hash para almacenar los números y sus contadores, y proporciona métodos para poder  ordenar los números por la cantidad de veces que aaparecen y calcular el producto de los tres números más frecuentes y menos frecuentes.
#ifndef CONTADOR_H
#define CONTADOR_H

#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include "HashTable.h"

using namespace std;

class Contador {

    private:
	HashTable<int>* hash;
	static bool es_mayor(const TableEntry<int> &te1, const TableEntry<int> &te2){
		if(te1.value != te2.value){
			return te1.value > te2.value;
		}
		return stoi(te1.key) > stoi(te2.key);
	}

	vector<TableEntry<int>> ordenar_vector(){
		vector<TableEntry<int>> v = hash->getEntries();
		if(v.size() < 3){
			throw runtime_error("Hacen falta al menos 3 numeros distintos");
		}
		sort(v.begin(), v.end(), es_mayor);
		return v;
	}

    public:
	Contador(int size){

		hash = new HashTable<int>(size);
	}
	~Contador(){
		delete hash;
	}

	void leer_fichero( const string& filename){
		ifstream file(filename, ios::in);
		if(!file.is_open()){
			throw runtime_error("Error opening file");
		}
		string num;
		while (file >> num){
			int contador = 0;
			try{
				contador = hash->remove(num);
			}catch(runtime_error &e){}
			hash->insert (num, contador+ 1);
		}
	}

	long long resultado_mayor(){
		vector<TableEntry<int>> v = ordenar_vector();
		return stoll(v[0].key) *stoll(v[1].key) * stoll(v[2].key);
	}

	long long resultado_menor(){
		vector<TableEntry<int>> v = ordenar_vector();
		int n = v.size();
		return stoll(v[n-1].key) * stoll(v[n-2].key) * stoll(v[n-3].key);
	}
};

#endif
