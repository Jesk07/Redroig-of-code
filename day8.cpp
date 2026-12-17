#include <iostream>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;
const string seed = "hrcqnwdf";
const int startIndex = 1454;
const int length = 16;

struct Node{
    string val;
    Node* left;
    Node* right;

    explicit Node(const string& s){
        this->val = s;
        this->left=nullptr;
        this->right = nullptr; 
    }
    
};

void freeTree(Node* node){
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}
int main(){
    Node* root = new Node(seed);
    Node* curr = root;

    int idx=0;
    int len=1;
    
    while ((int)curr->val.size() < startIndex + length){
        string nxt = curr->val.substr(idx,len);
        reverse(nxt.begin(),nxt.end());
        curr->left = new Node(nxt);
        curr->right = new Node(curr->val + nxt);

        curr = curr->right;
        idx++;
        len++;
    }
    cout << curr->val.substr(startIndex-1,length) << "\n";
    freeTree(root);

    return 0;
}