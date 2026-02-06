
#ifndef LESSONS_TREE_LAB7_H
#define LESSONS_TREE_LAB7_H
#include "memory"
#include "queue.h"
#include <stack>
const int treeOk      = 0;
const int treeNotMem  = 1;
const int treeUnder   = 2;
typedef void* baseType;
typedef struct element *ptrelT;
typedef struct element {
    baseType data;
    ptrelT lSon;
    ptrelT rSon;
} PtrEl;
typedef PtrEl *Tree;
unsigned Size;
short treeError;

//Дерево в динамической памяти (базовый тип — произвольный).
// инициализация дерева
void InitTree(Node *T, unsigned size) {
   *T = nullptr;
   Size = size;
   treeError = treeOk;
}
// создание корня
void CreateRoot(Node *T, baseType val){
    if(*T){
        treeError = treeUnder;
        return;
    }
    *T = new PtrEl;
    if (*T == nullptr) {
        treeError = treeNotMem;
        return;
    }
    (*T)->data = new char[Size];
    memcpy((*T)->data,val,Size);
    (*T)->lSon = nullptr;
    (*T)->rSon = nullptr;
    Size++;
    treeError = treeOk;
}

// запись данных
void WriteDataTree(Node *T, baseType E){
    if(*T == nullptr){
        CreateRoot(T,E);
        treeError = treeOk;
        return;
    }
    if(memcmp((*T)->data,E,Size) == -1){
        WriteDataTree(&((*T)->rSon),E);
    }else{
        WriteDataTree(&((*T)->lSon),E);
    }
}
// чтение
void ReadDataTree(Node *T, baseType *E){
    if(!*T){
        treeError = treeNotMem;
        return;
    }
    if(Size == 0){
        treeError = treeUnder;
        return;
    }
    memcpy(E,(*T)->data,sizeof(Size));

}
// 1 — есть левый сын, 0 — нет
int IsLSon(Node *T){
    if(!*T){
        treeError = treeNotMem;
        return 0;
    }
    return (*T)->lSon != nullptr;
}
// 1 — есть правый сын, 0 — нет
int IsRSon(Node *T){
    if(!*T){
        treeError = treeNotMem;
        return 0;
    }
    return (*T)->rSon != nullptr;
}
// перейти к левому сыну
// T — адрес ячейки, содержащей адрес текущей вершины
// TS — адрес ячейки, содержащей адрес корня левого поддерева (левого сына)
void MoveToLSon(Node *T, Node *TS){
    if(!*T  && !*TS && (*T)->lSon){
        treeError = treeNotMem;
        return;
    }
    *TS = (*T)->lSon;
}
// перейти к правому сыну
void MoveToRSon(Node *T, Node *TS){
    if(!*T  && !*TS && !(*T)->rSon){
        treeError = treeNotMem;
        return;
    }
    *TS = (*T)->rSon;
}
// 1 — пустое дерево, 0 — не пустое
int IsEmptyTree(Node *T){
    if(!*T){
        treeError = treeOk;
        return 1;
    }
    return 0;
}
void dfs(Node t){
    if(t == nullptr){
        return;
    }
    dfs(t->lSon);
    std::cout<<*(int *)t->data<<' ';
    dfs(t->rSon);
}
void bfs(Node t){
    Fifo f;
    InitFifo(&f,sizeof (PtrEl*),1000);
    if(t != nullptr){
        PutFifo(&f,&t);
    }
    while(!EmptyFifo(&f)){
        PtrEl * node;
        GetFifo(&f,&node);
        std::cout<<*(char*)node->data<<' ';
        if(node->rSon!= nullptr){
            PutFifo(&f,&node->rSon);
        }
        if(node->lSon!= nullptr){
            PutFifo(&f,&node->lSon);
        }
    }
}

// удаление дерева
void DelTree(Node *T){
    if((*T)->rSon == nullptr || (*T)->lSon == nullptr){
        delete *T;
        return;
    }
    DelTree(&(*T)->rSon);
    DelTree(&(*T)->lSon);
    delete[] (char*)(*T)->data;
    delete *T;
    *T = nullptr;
}

#endif //LESSONS_TREE_LAB7_H
