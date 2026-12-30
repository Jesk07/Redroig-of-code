#ifndef GRAFO_H
#define GRAFO_H
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Nodo.h"
#include "BSTree.h"
#include <queue>

using namespace std;

class Grafo {

    private:

	Nodo* root ;
	BSTree<long long>* vistos;
	BSTree<long long>* vistos_p1;
	vector<string> botones;
	long long suma;
	long long suma_parte1;

long long pulsar(long long valor, string boton){
  if(boton.empty()){ throw runtime_error("Boton vacio"); }
	if(boton =="bksp"){

		return valor / 10;
	}
	if(boton == "oct"){
		long long resultado = 0;

		long long cifra = 1;
		while(valor > 0){
			resultado = resultado + (valor % 8) * cifra;
			cifra = cifra * 10;
			valor = valor / 8;
		}
		 return resultado;
	}
	if(boton[0] =='*'){
		return valor *stoll(boton.substr(1));
	}
	if(boton[0] =='/'){
	long long divisor =stoll(boton.substr(1));
	if(divisor == 0){ throw runtime_error("Division por cero en boton"); }
		return valor /divisor;
	}
	if(boton.find("->") != string::npos){
	if(boton.size() < 4){ throw runtime_error("Formato de reemplazo invalido"); }
		string s = to_string(valor);
	for(int i = 0; i < (int)s.size(); i++){
			if(s[i] == boton[0]){
				s[i] = boton[3];
			}
		}
		return stoll(s);
	}
	if(valor == 0){
		return stoll(boton);
	}
	return stoll(to_string(valor) + boton);
}

void construir_p1(){
	queue<pair<long long, int>> cola;
	cola.push({0, 0});

	while(!cola.empty()){
		long long actual = cola.front().first;
		int prof = cola.front().second;
		cola.pop();

		if(prof >= 3){
			continue;
		}

		for(int i = 0; i < (int)this->botones.size(); i++){
			long long nuevo = pulsar(actual, this->botones[i]);
			if(nuevo < 0){
				continue;
			}
			if(nuevo > 9999){
				nuevo = actual;
			}
			try{
				this->vistos_p1->insert(nuevo);
				this->suma_parte1 = this->suma_parte1 + nuevo;
			}catch(const runtime_error&){
				continue;
			}
			cola.push({nuevo, prof + 1});
		}
	}
}

void construir(Nodo* n){
	for(int i = 0; i < (int)this->botones.size(); i++){
		long long nuevo = pulsar(n->elem, this->botones[i]);
		if(nuevo < 0 || nuevo > 9999){
			continue;
		}
		try{
			this->vistos->insert(nuevo);
		}catch(const runtime_error&){

			continue;
		}
		this->suma = this->suma + nuevo;
		Nodo* hijo = new Nodo(nuevo);

		n->next.push_back(hijo);
		construir(hijo);
	}
}

	void delete_cascade(Nodo* n){
		if(n != nullptr){

			for(int i = 0; i < (int)n->next.size(); i++){
				delete_cascade(n->next[i]);
			}
			delete n;
		}
	}

    public:
	Grafo(){
		this->root =nullptr;

		this->vistos = new BSTree<long long>();
		this->vistos_p1 = new BSTree<long long>();

		this->suma =0;
		this->suma_parte1 =0;
	}
	Grafo(const Grafo&){ 
		throw runtime_error("Grafo no se puede copiar"); 
	}
	Grafo& operator=(const Grafo&){ 
		throw runtime_error("Grafo no se puede asignar");
	}

	~Grafo(){
	delete_cascade(this->root);
	this->root =nullptr;
	delete this->vistos;
	this->vistos =nullptr;
	delete this->vistos_p1;
	this->vistos_p1 =nullptr;
	}

	void leer_fichero(const string& filename){
	ifstream file(filename);
	if(!file.is_open()){
		throw runtime_error("Error opening file");
	}
	string boton;

	 while(file >> boton){
		if(boton.size() >= 2 && boton[0] == '[' && boton[boton.size() - 1] == ']'){
			boton = boton.substr(1, boton.size() - 2);
		}
		this->botones.push_back(boton);
	}
	if(this->botones.size() == 0){
		throw runtime_error("No hay botones en el fichero");
	}

	this->root = new Nodo(0);

	this->vistos->insert(0);
	this->vistos_p1->insert(0);
	construir_p1();
	construir(this->root);
}

	int size(){

		return this->vistos->size();
	}

	long long resultado_parte1(){

		return this->suma_parte1;
	}

	long long resultado_parte2(){

		return this->suma;
	}

	long long resultado(){

		return this->suma;
	}
};

#endif
