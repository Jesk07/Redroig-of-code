//hemos adaptado la versión de antes y hemos construído una clase Contador para facilitar la funcionalidad de contar los números y calcular el resultado mayor y menor.Utiliza una tabla hash para almacenar los números y sus contadores, y proporciona métodos para poder  ordenar los números por la cantidad de veces que aaparecen y calcular el producto de los tres números más frecuentes y menos frecuentes.
/*
 * Trazabilidad IA / Verificación (Rúbrica Miguel):
 * - Base: clase Contador con tabla hash encadenada de prácticas.
 * - Apoyo IA: refactorización de caché de ordenación, control de copia y lectura de fichero.
 * - Verificación: comprobado con input_prueba_Day1.txt y input_Day1.txt.
 */
#ifndef CONTADOR_H
#define CONTADOR_H
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "HashTable.h"

using namespace std;

class Contador {
private:
    HashTable<int>* hash;
    vector<TableEntry<int>> ordenados;
    bool estan_ordenados = false;

    static bool es_mayor(const TableEntry<int>& te1, const TableEntry<int>& te2) {
        if (te1.value != te2.value) {
            return te1.value > te2.value;
         }
        return stoll(te1.key) > stoll(te2.key);
    }

    const vector<TableEntry<int>>& ordenar_vector() {
        if (!estan_ordenados) {
            ordenados = hash->getEntries();
            if (ordenados.size() < 3) {
                throw runtime_error("Hacen falta al menos 3 numeros distintos");
            }
            sort(ordenados.begin(), ordenados.end(), es_mayor);
            estan_ordenados = true;
        }
        return ordenados;
    }

public:
    Contador(int size) {
        hash =new HashTable<int>(size);
        estan_ordenados = false;
    }
    ~Contador() {
        delete hash;
        hash =nullptr;
    }
    Contador(const Contador& otro) {
        throw runtime_error("Contador no se puede copiar");
    }

    Contador& operator=(const Contador& otro) {
        throw runtime_error("Contador no se puede asignar");
    }

    void leer_fichero(const string& filename) {
      ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Error al abrir el fichero");
        }
        string num;
        bool hubo_cambios = false;
        while (file >> num) {
            int contador = 0;
            try {
                contador = hash->remove(num);
            } catch (const runtime_error&) {
                contador = 0;
            }
            hash->insert(num, contador + 1);
            hubo_cambios = true;
		}
        if (hubo_cambios) {
            estan_ordenados =false;
        }
    }

    long long resultado_mayor() {
        const vector<TableEntry<int>>& v = ordenar_vector();
		
        return stoll(v[0].key) * stoll(v[1].key) * stoll(v[2].key);
    }

    long long resultado_menor() {
        const vector<TableEntry<int>>& v = ordenar_vector();
        size_t n = v.size();
        return stoll(v[n - 1].key) * stoll(v[n - 2].key) * stoll(v[n - 3].key);
     }
};

#endif

