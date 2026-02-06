
#ifndef LESSONS_LIST_H
#define LESSONS_LIST_H
#include "iostream"
#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <vector>
#include <math.h>
#include <algorithm>
#include <windows.h>
#include "numeric"
#include <climits>
#include <cctype>
#include <cfloat>
#include <exception>
#include "lab12.h"
class EListEmpty:std::exception{};
class EListNotMem:std::exception{};
class EListEnd:std::exception{};

using T = int;
struct Node{
    T data;
    Node *next;
};
class List{
    Node *start;
    Node *current;
    size_t size;
public:
    List():start(nullptr),current(nullptr),size(0){}
    [[nodiscard]] size_t getSize()const{
        return size;
    }
    void insertAfter(T data){
        if(current == nullptr){
            insertFirst(data);
        }else{
            Node *node =new Node(data,current->next);
            if(node == nullptr){
                throw EListNotMem();
            }
            current->next = node;
            ++size;
        }
    }
    void insertFirst(T data){
        Node *node = new Node(data,start);
        if(node == nullptr){
            throw EListNotMem();
        }
        start = node;
        current = start;
        ++size;
    }
    void deleteFirst(){
        Node *t = start->next;
        delete start;
        start =t;
    }
    void deleteCurrentAfter(){
        if(size == 0){
            throw EListEmpty();
        }
        if(current->next == nullptr){
            throw EListEnd();
        }

        Node *t = current->next->next;
        delete current->next;
        current->next = t;
    }
    void clear(){
        while (start != nullptr){
            Node* t = start->next;
            delete start;
            start = t;
        }
        start = nullptr;
        current= nullptr;
        size = 0;
    }


}
#endif //LESSONS_LIST_H
