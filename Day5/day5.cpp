#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>
#include <set>

using namespace std;

vector<string>& input_file (const string& filename, vector<string>& vec){
    ifstream file(filename, ios::in);
    if(!file.is_open()){
        throw runtime_error("No se ha podido abrir el fichero");
    }
    string str;
    while(file >> str){
        if(str.size() >= 2 && str.front() == '[' && str.back() == ']')
            str = str.substr(1, str.size() - 2);
        vec.push_back(str);
    }
    file.close();
    return vec;

}


class Node{
    public:
        long long data;
        vector<Node*> next;

        Node(long long d){
            data = d;
        }
        ~Node(){                        
            for(Node* n : next){
                delete n;
            }
        }
};
long long pulsar(long long valor, string boton){
    if(boton == "bksp"){                
        return valor / 10;
    }
    if(boton == "oct"){                 
        long long resultado = 0;
        long long cifra = 1;
        while(valor > 0){
            resultado += (valor % 8) * cifra;
            cifra *= 10;
            valor /= 8;
        }
        return resultado;
    }
    if(boton[0] == '*'){
        return valor * stoll(boton.substr(1));
    }
    if(boton[0] == '/'){
        return valor / stoll(boton.substr(1));
    }
    if(boton.find("->") != string::npos){      
        string s = to_string(valor);
        for(size_t i = 0; i < s.size(); i++){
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


void construir(Node* nodo, const vector<string>& botones, set<long long>& vistos){
    for(string boton : botones){
        long long nuevo = pulsar(nodo->data, boton);
        if(nuevo > 9999){                   // más de 4 cifras: el botón no hace nada
            continue;
        }
        if(vistos.count(nuevo) == 0){       // solo seguimos por números que no habíamos visto
            vistos.insert(nuevo);
            Node* hijo = new Node(nuevo);
            nodo->next.push_back(hijo);
            construir(hijo, botones, vistos);
        }
    }
}

void recorrer(Node* nodo, set<long long>& numeros){
    numeros.insert(nodo->data);
    for(Node* n : nodo->next){
        recorrer(n, numeros);
    }
}


int main(void){
    vector<string> botones;
    try{
        input_file("inputday5.txt", botones);
    } catch (const exception& e){
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    Node* raiz = new Node(0); 
set<long long> vistos = {0};
construir(raiz, botones, vistos);
    

    set<long long> numeros;
    recorrer(raiz, numeros);
    long long suma = 0;
    for(long long n : numeros){
        suma += n;
    }
    cout << suma << endl;

    delete raiz;
    return 0;
}
