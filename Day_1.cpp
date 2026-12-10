/*Hemos hecho el programa del Día 1 pensando en la eficiencia del ordenador.
 Según Google, el programa es mas eficiente mediante el uso de una tabla hash 
 cuyos indices son la diferencia entre el valor maximo y minimo cuando el rango
 de valores es menor o igual a 1000000, mientras que para rangos mayores se 
 utiliza un enfoque diferente: tabla hash con colisiones, cuya hash_key hemos 
 optado por el el valor modulo 10 */
 /*También incluye la segunda estrella: multiplicación de los tres valores menos 
 frecuentes con la misma distinción*/




#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <climits>   




using namespace std;

 struct Nodo{ 
    int valor;
    int contador;
    Nodo* next;
};


void leer_vector(const string& filename, vector<int>& v, int& mn, int& mx){
    ifstream file(filename,ios::in);
    if(!file.is_open()){
        throw runtime_error("Error opening file");
    }
    int num;
     mn = INT_MAX;
     mx = INT_MIN;
    while(file >> num){
        v.push_back(num);
        mn = min(mn,num);
        mx = max(mx,num);

    }
}
void hashTable_menor(const vector<int>& v, int mn, int mx, vector<Nodo*>& hash){
    hash.resize(mx - mn + 1, nullptr);
    for(int i:v){
        int indice = i - mn;
        if(hash[indice] == nullptr){
            hash[indice] = new Nodo{i,1,nullptr};
        }else{
            hash[indice]->contador = hash[indice]->contador + 1;
        }
    }   
}
int hash_key(int valor){
    return valor % 10;
}
void hashTable_mayor(const vector<int>& v, vector<Nodo*>& hash){
    hash.resize(10,nullptr);
    for(int i:v){
        int indice = hash_key(i);
        if(hash[indice] == nullptr){
            hash[indice] = new Nodo{i,1,nullptr};
        }else{
            Nodo* aux = hash[indice];
            while(aux != nullptr){
                if(aux->valor == i){
                    aux->contador++;
                    break;
                }
                if(aux->valor != i && aux->next == nullptr){
                    aux->next = new Nodo{i,1,nullptr};
                    break;
                }
                aux = aux->next;
            }

    }
}
}
void encontrar_mayor_menor(const vector<Nodo*>& hash, int& primero, int& segundo, int& tercero){
    int c1=0,c2=0,c3=0;
    for(int i = 0; i < hash.size(); i++){
        if(hash[i]!= nullptr){
            int valor = hash[i]->valor;
            int cont = hash[i]->contador;
            if(cont > c1){
                c3 = c2;
                c2 = c1;
                c1 = cont;
                tercero = segundo;
                segundo = primero;
                primero = valor;
            }else if(cont > c2){
                c3 = c2;
                c2 = cont;
                tercero = segundo;
                segundo = valor;
            }else if(cont > c3){
                c3 = cont;
                tercero = valor;
            }
        }
    }
}
void encontrar_mayor_mayor(const vector<Nodo*>& hash, int& primero, int& segundo, int& tercero){
    int c1=0,c2=0,c3=0;
    for(int i = 0; i < hash.size(); i++){
        Nodo* aux = hash[i];
        while(aux != nullptr){
            int valor = aux->valor;
            int cont = aux->contador;
            if(cont > c1){
                c3 = c2;
                c2 = c1;
                c1 = cont;
                tercero = segundo;
                segundo = primero;
                primero = valor;
            }else if(cont > c2){
                c3 = c2;
                c2 = cont;
                tercero = segundo;
                segundo = valor;
            }else if(cont > c3){
                c3 = cont;
                tercero = valor;
            }
            aux = aux->next;
        }
    }
}
void encontrar_menor_menor(const vector<Nodo*>& hash, int& primero, int& segundo, int& tercero){
    int c1=INT_MAX,c2=INT_MAX,c3=INT_MAX;
    for(int i = 0; i< hash.size(); i++){
        if(hash[i] != nullptr){
            int valor = hash[i]->valor;
            int cont = hash[i]->contador;
            if(cont < c1){
                c3 = c2;
                c2 = c1;
                c1 = cont;
                tercero = segundo;
                segundo = primero;
                primero = valor;
            }else if(cont < c2){
                c3 = c2;
                c2 = cont;
                tercero = segundo;
                segundo = valor;
            }else if(cont < c3){
                c3 = cont;
                tercero = valor;
            }
        }
    }
}
void encontrar_menor_mayor(const vector<Nodo*>& hash, int& primero, int& segundo, int& tercero){
    int c1=INT_MAX,c2=INT_MAX,c3=INT_MAX;
    for(int i = 0; i < hash.size(); i++){
        Nodo* aux = hash[i];
        while(aux != nullptr){
            int valor = aux->valor;
            int cont = aux->contador;
            if(cont < c1){
                c3 = c2;
                c2 = c1;
                c1 = cont;
                tercero = segundo;
                segundo = primero;
                primero = valor;
            }else if(cont < c2){
                c3 = c2;
                c2 = cont;
                tercero = segundo;
                segundo = valor;
            }else if(cont < c3){
                c3 = cont;
                tercero = valor;
            }
            aux = aux->next;
        }
    }
}






int main(void){

const string filename = "input.txt";
vector<int> v;
vector<Nodo*> hash;
int mn, mx;
int primero = 0, segundo = 0, tercero = 0;
try{
    leer_vector(filename, v, mn, mx);
}
catch(const exception& e){
    cerr << "Error: " << e.what() << endl;
    return 1;
}
if(mx <= 1000000){
hashTable_menor(v, mn, mx, hash);
encontrar_mayor_menor(hash, primero, segundo, tercero);

cout << "Los tres numeros mas frecuentes mayores son: " << primero << ", " << segundo << ", " << tercero << endl;
int resultado = primero * segundo * tercero;
cout << "El resultado es: " << resultado << endl;

}else if(mx > 1000000){
hashTable_mayor(v, hash);
encontrar_mayor_mayor(hash, primero, segundo, tercero);
cout << "Los tres numeros mas frecuentes mayores son: " << primero << ", " << segundo << ", " << tercero << endl;
int resultado = primero * segundo * tercero;
cout << "El resultado es: " << resultado << endl;
 
}
if(mx <= 1000000){
hashTable_menor(v, mn, mx, hash);
encontrar_menor_menor(hash, primero, segundo, tercero);

cout << "Los tres numeros mas frecuentes menores son: " << primero << ", " << segundo << ", " << tercero << endl;
int resultado = primero * segundo * tercero;
cout << "El resultado es: " << resultado << endl;

}else if(mx > 1000000){
hashTable_mayor(v, hash);
encontrar_menor_mayor(hash, primero, segundo, tercero);
cout << "Los tres numeros mas frecuentes menores son: " << primero << ", " << segundo << ", " << tercero << endl;
int resultado = primero * segundo * tercero;
cout << "El resultado es: " << resultado << endl;
 
}
     return 0;
}