#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
      //miembros privados
	int nelem;
	BSNode<T> *root;
	
    public:
      // miembros públicos
    BSTree(){
	nelem = 0;
    root = NULL;
    }
    
int size() const{
    return nelem;
}
      // búsqueda de elementos
    T search(T e) const{
	BSNode<T>* n = search(root,e);
    if(n == nullptr) throw runtime_error("Elemento no encontrado");
    return n->elem;
    }
BSNode<T>* search(BSNode<T>* n,T e) const{
	if (n == NULL) return NULL;
    while (n != NULL){
	if (n->elem == e) return n;
    n = (n->elem < e) ? n->right : n->left;
    }
    return NULL;
    }
      // búsqueda del elemento máximo
    T max() const{
	return max(root);
    }
T max(BSNode<T>* n) const{
    if(n == nullptr) {
        throw runtime_error("Árbol vacío");
    }
	if (n->right == NULL) return n->elem;
    return max(n->right);
    }
      // impresión en orden

    T operator[](T e) const{
        return search(e);
    }
      // inserción de elementos
void insert(T e){
    root = insert(root,e);
}
BSNode<T>* insert(BSNode<T>* n,T e){
    if (n == NULL) {
        n = new BSNode<T>(e);
        nelem++;
}else if(n->elem == e){
    throw runtime_error("Elemento duplicado");
    return n;
}else if (n->elem < e) {
    n->right = insert(n->right,e);
}else{
    n->left = insert(n->left,e);
    
    }
    return n;
}

      // recorrido e impresión del árbol
friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
    out << "Arbol de " << bst.nelem << " elementos" << endl;
    bst.print_inorder(out,bst.root);
    return out;
}
void print_inorder(std::ostream &out,BSNode<T>* n) const{
    if (n == NULL) return;
    print_inorder(out,n->left);
    out << n->elem << " ";
    print_inorder(out,n->right);
    
}
      // eliminación de elementos
void remove(T e){
    root = remove(root,e);
}


BSNode<T>* remove(BSNode<T>* n, T e){
    if (n == nullptr)
        throw std::runtime_error("Elemento no encontrado");

    if (n->elem < e)
        n->right = remove(n->right, e);
    else if (n->elem > e)
        n->left = remove(n->left, e);
    else {
        if (n->left != nullptr && n->right != nullptr) {
            
            n->elem = max(n->left);
            n->left = remove_max(n->left);
        } else {
            
            BSNode<T>* aux = n;
            if (n->left == nullptr) n = n->right;
            else n = n->left;
            delete aux;
        }
        nelem--;
    }
    return n;
}
    
BSNode<T>* remove_max(BSNode<T>* n){
    if (n->right == nullptr) {
        BSNode<T>* aux = n->left;
        delete n;
        return aux;
    }
    n->right = remove_max(n->right);
    return n;
}

     

  
	
	
      // destrucción
    ~BSTree(){
        delete_cascade(root);
        nelem = 0;
    }
    void delete_cascade(BSNode<T>* n){
        if (n != NULL){
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }
    
};

#endif
