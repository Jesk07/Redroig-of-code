#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include <string>
#include <vector>

#include "ListLinked.h" 

using namespace std;

template <typename V>
class HashTable: public Dict<V> {

    private:
    int n;
	int max;
	ListLinked<TableEntry<V>>* table;

    public:
        HashTable(int size){
		max = size;
		table = new ListLinked<TableEntry<V>>[max];
		n = 0;
		
	}
	~HashTable(){
		delete[] table;	
	}
	int capacity(){
		return max;
	}
	V operator[](string key){
		int indice = this->h(key);
		ListLinked<TableEntry<V>>& cubeta = table[indice];
		for( int i = 0; i< cubeta.size();i++){
			TableEntry<V> entrada = cubeta.get(i);
			if( entrada.key == key){
				return entrada.value;
			}
		}
		throw runtime_error("Esta clave no se ha encontrado en el diccionario");
	}
	
	friend std::ostream& operator<<(std::ostream &out,const HashTable<V> &th){
		out << "======== TABLA HASH ========" << endl;
		out << "Número de entradas: " << th.n << endl;
		out << "Capacidad total: " << th.max << endl;

		for ( int i = 0; i < th.max ; i++){
			out << "Cubeta " << i << ": "; 
		        ListLinked<TableEntry<V>>& cubeta = th.table[i];
			for ( int j = 0; j < cubeta.size();j++){
				out << cubeta.get(j) << " ";
			}
			out << endl;
		}


		return out;

	}
   private:
	int h(string key){
		unsigned int res = 0;
		for (unsigned char c : key ){
			res = res * 31 + c;
		}

		return (res % max);
	}
   public:

	void insert(string key, V value){
		int indice = h(key);
		ListLinked<TableEntry<V>>& cubeta = table[indice];
		for( int i = 0; i < cubeta.size(); i++){
			if(cubeta.get(i).key == key){
				throw runtime_error("La clave ya existe en el diccionario");
			}
		}
		cubeta.prepend(TableEntry<V> (key,value));
		n++;
	}
	V search(string key) {
   		int indice = h(key);
   		ListLinked<TableEntry<V>>& cubeta = table[indice];

   	        for (int i = 0; i < cubeta.size(); ++i) {
      			TableEntry<V> entrada = cubeta.get(i);
        			if (entrada.key == key) {
           				return entrada.value;
                                 }
    			}

    		throw std::runtime_error("Clave no encontrada en el diccionario");
     	}
	V remove(string key){
		int indice = h(key);
		ListLinked<TableEntry<V>>& cubeta = table[indice];

		for(int i = 0; i < cubeta.size(); i++){
			TableEntry<V> entrada = cubeta.get(i);
				if(entrada.key == key){
					cubeta.remove(i);
					n--;
					return entrada.value;
				}
			}
		throw runtime_error("No se ha podido eliminar el par clave-valor");
	}

	int entries(void){

		return n;
	}

	void increment(const string& key, V delta = 1) {
    int indice = h(key);
    ListLinked<TableEntry<V>>& cubeta = table[indice];

    // Si mantienes un puntero/iterador interno o un método updateValue en ListLinked,
    // evitas recorrer con get(i) desde el principio.
    for (int i = 0; i <cubeta.size(); i++) {
        TableEntry<V> entrada = cubeta.get(i);
        if (entrada.key == key) {
            cubeta.remove(i);
            cubeta.prepend(TableEntry<V>(key, entrada.value + delta));
            return;
        }
    }
    cubeta.prepend(TableEntry<V>(key, delta));
    n++;
	}

	vector<TableEntry<V>> getEntries() const {
    vector<TableEntry<V>> res;
    res.reserve(n);
    for (int i = 0; i< max; ++i) {
        const ListLinked<TableEntry<V>>& cubeta = table[i];
        for (int j = 0; j < cubeta.size(); ++j) {
            res.push_back(cubeta.get(j));
        }
    }
    return res;
	}

};

#endif
