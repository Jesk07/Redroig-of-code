#ifndef ARBOL_H
#define ARBOL_H

#include <fstream>

#include <string>
#include <algorithm>
#include <stdexcept>
#include "BSNode.h"

using namespace std;

class Arbol {

    private:
	    BSNode<string>* root;
    	BSNode<string>* ultimo;
    	int nelem;
    	string seed;
    	int inicio;
	   int longitud;

	string leer_valor(ifstream &file){

		string linea;
		getline(file, linea);
		int pos = linea.find(':');
		if(pos == -1){
			throw runtime_error("Formato del fichero incorrecto");
		}

		string valor =linea.substr(pos + 1);
		while(valor.size() > 0 && valor[0] == ' '){
			valor = valor.substr(1);
		}
		return valor ;
	}

	void construir(){ 

		this->root = new BSNode<string>(this->seed);
		this->nelem = 1;
		BSNode<string>* aux = this->root;
		int pos = 0;
		int tam = 1;

		while((int)aux->elem.size() < this->inicio + this->longitud){
			string trozo = aux->elem.substr(pos, tam);
			reverse(trozo.begin(), trozo.end());

			aux->left = new BSNode<string>(trozo);
			aux->right = new BSNode<string>(aux->elem + trozo);
			this->nelem = this->nelem + 2;

			aux = aux->right;
			pos++;
			tam++;
		}
		this->ultimo = aux;
	}

	void delete_cascade(BSNode<string>* n){
		if(n != nullptr){
			delete_cascade(n->left);
			delete_cascade(n->right);
			delete n;
		}
	}

    public:
	Arbol(){
		this-> root = nullptr;
		this-> ultimo = nullptr;
		this-> nelem =0;
		this->inicio =0;
		this->longitud = 0;
	}

	~Arbol(){
		delete_cascade(this->root);
	}

	void leer_fichero(const string& filename){
		ifstream file(filename, ios::in);
		if(!file.is_open()){
			throw runtime_error("Error opening file");
		}
		this->seed = leer_valor(file);
		this->inicio = stoi(leer_valor(file));
		this->longitud = stoi(leer_valor(file));

		if(this->seed.size() == 0){
			throw runtime_error("La seed esta vacia");
		}
		if(this->inicio < 1){
			throw runtime_error("La posicion de inicio tiene que ser mayor que 0");
		}
		construir();
	}

	int size(){
		return this->nelem;
	}

	string password(){
		if(this->ultimo == nullptr){
			throw runtime_error ("El arbol esta vacio");
		}
		return this->ultimo->elem.substr(this->inicio - 1, this->longitud);
	}
};

#endif
