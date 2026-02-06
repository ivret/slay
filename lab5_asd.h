#ifndef LESSONS_LAB5_ASD_H
#define LESSONS_LAB5_ASD_H
#include <memory>
#define   sizeList    100
#define   Index 100000
const int listOk = 0;
const int listNotMem = 1;
const int listUnder = 2;
const int listEnd  = 3;
typedef void  *baseType;
typedef baseType TMemList[Index];
typedef   unsigned ptrelT;

typedef   struct List {
    TMemList PMemList;
    ptrelT ptr;
    unsigned int N; // длина списка
    unsigned int sizeMem;
}List;// размер массива

short listError;

void InitList(List *L,unsigned sizeMem){
    if(sizeMem > Index){
        listError = listNotMem;
        return;
    }
    L->sizeMem = sizeMem;
    L->N = 0;
    L->ptr = 0;
    listError = listOk;
}
void PutList(List *L, baseType E){
    if(Index < L->N +1){
        listError= listNotMem;
        return;
    }
    L->PMemList[L->N] = new char[L->sizeMem];
    memcpy(L->PMemList[L->N],E,L->sizeMem);
    L->N++;
}

void GetList(List *L, baseType *E){
    if(!L){
        listError = listNotMem;
        return;
    }
    if(L->N == 0){
        listError = listEnd;
        return;
    }
    memcpy(*E, L->PMemList[L->ptr], L->sizeMem);

    delete[] (char*)L->PMemList[L->ptr];
    for (unsigned int j = L->ptr; j < L->N - 1; ++j) {
        L->PMemList[j] = L->PMemList[j + 1];
    }
    if (L->ptr >= L->N) L->ptr = L->N - 1;
    L->N--;
    listError = listOk;
}

void ReadList(List *L, baseType *E){
    if(!L|| !E){
        listError = listNotMem;
        return;
    }
    if(L->ptr > L->N){
        listError = listUnder;
    }
    memcpy(*E,L->PMemList[L->ptr],L->sizeMem);
}
int FullList(List *L){
    if(!L){
        listError = listNotMem;
        return false;
    }
    if(L->N == Index){
        listError = listEnd;
        return true;
    }
    listError = listOk;
    return false;

}
bool isEmpty(List *l){
    if(!l){
        listError = listNotMem;
        return false;
    }
    return l->N == 0;
}
int EndList(List *L){
    if(!L){
        listError = listNotMem;
        return false;
    }
    if(L->ptr == L->N-1){
        listError = listEnd;
        return true;
    }
    listError = listOk;
    return false;
}
unsigned int Count(List *L){
    if(!L){
        listError = listNotMem;
        return false;
    }
    return L->N;
}
void BeginPtr(List *L){
    if(!L){
        listError = listNotMem;
        return;
    }
    L->ptr = 0;
    listError = listOk;
}
void EndPtr(List *L){
    if(!L){
        listError = listNotMem;
        return;
    }
    L->ptr = L->N-1;
    listError = listOk;
}
void MovePtr(List *L){
    if(!L){
        listError = listNotMem;
        return;
    }
    L->ptr++;
    listError = listOk;
}
void MoveTo(List *L, unsigned int n){
    if(!L){
        listError = listNotMem;
        return;
    }
    if(n >= L->N){
        listError = listUnder;
        return;
    }
    L->ptr = n;
    listError = listOk;
}
void DoneList(List *L){
    if(!L){
        listError = listNotMem;
        return;
    }
    if(L->N == 0){
        listError = listOk;
        return;
    }
    for (int i = 0; i < L->N; ++i) {
        delete[] *(char**)L->PMemList[i];
        delete[] (char*)L->PMemList[i];
    }
    L->N = 0;
    L->ptr = 0;
}
void CopyList(List *L1,List *L2){
    if(!L1 || !L2){
        listError = listNotMem;
        return;
    }
    for (int i = 0; i < L1->N; ++i) {
        PutList(L2,L1->PMemList[i]);
    }
}

long long min(List *L){
    long long res = 0;
    for (int i = 0; i < L->N; ++i) {
        res += *(int*)L->PMemList[i];
    }
    long long min = abs(*(int*)L->PMemList[0] - res);
    for (int i = 1; i < L->N; ++i) {
        if(min > abs(*(int *)L->PMemList[i] - res)){
            min = abs(*(int *)L->PMemList[i] - res);
        }
    }
    return min;
}
#endif //LESSONS_LAB5_ASD_H
