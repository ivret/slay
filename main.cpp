#include <iostream>
#include <sstream>
#include <string>
#include <vector>
//#include "tree_classic.h"
//#include <windows.h>
//#include <cmath>
//#include "xz.h"
//#include <memory>
//#include <fstream>
//#include <cctype>
//void insertToken(std::string& s, Table* fd) {
//    char* r = new char[s.size() + 1];
//    int len = 0;
//
//    for (char c : s) {
//        if (c != ' ') {
//            r[len++] = c;
//        } else {
//            r[len] = '\0';
//            if (!PutTable(fd, &r, compareStr)) {
//                delete[] r;
//            }
//            r = new char[s.size() + 1];
//            len = 0;
//        }
//    }
//    r[len] = '\0';
//    if (!PutTable(fd, &r, compareStr)) {
//        delete[] r;
//    }
//}
//void getTableWorkWords(Table* work_words){
//    std::fstream file("D:\\study\\oop\\lessons\\work_words");
//    if(!file.is_open()){
//        std::cerr<<"ошибка открытия";
//        return;
//    }
//    std::string line;
//    while (std::getline(file,line)) {
//        insertToken(line, work_words);
//    }
//}
//void getTableSymbols(Table* symbols){
//    std::fstream file("D:\\study\\oop\\lessons\\symbol");
//    if(!file.is_open()){
//        std::cerr<<"ошибка открытия";
//        return;
//    }
//    std::string line = "";
//    while (std::getline(file,line)) {
//        insertToken(line, symbols);
//    }
//}




//void printChildren(TreeNode* node) {
//    if (!node->firstChild) {
//        std::cout << "Нет детей\n";
//        return;
//    }
//
//    ChildNode* current = node->firstChild;
//    while (current) {
//        std::cout << current->node->data << " ";
//        current = current->next;
//    }
//    std::cout << "\n";
//}


// Ваши структуры и функция naryToBinary
//void print(Node* root, int depth = 0) {
//    if (!root) return;
//    print(root->left, depth + 1);
//    std::cout << "key = " << root->key << ", depth = " << depth << "\n";
//    print(root->right, depth + 1);
//}
#define stackSize 100
using baseType = void*;
struct Stack{
    baseType buf[stackSize];
    int top;
    Stack():top(-1){}
};
void putStack(Stack *s,baseType E){

}
int main() {
//    std::vector<float> keys = {0.1, 0.2, 0.3, 0.4};
//    Node* root = getRoot(keys);
//    std::cout<<root->key;





    return 0;
//    Table t1;
//    Table t2;
//    int sizeMem = sizeof (char*);
//    InitTable(&t1,sizeMem);
//    InitTable(&t2,sizeMem);
//    getTableSymbols(&t1);
//    getTableWorkWords(&t2);
//    res(&t1,&t2);
//    DoneTable(&t1);
//    DoneTable(&t2);

}



