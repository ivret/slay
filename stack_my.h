

#ifndef LESSONS_STACK_MY_H
#define LESSONS_STACK_MY_H
#include "lab5_asd.h"

const int stackOk = listOk;
const int stackUnder = listUnder;
const int stackOver = listNotMem;
int stackError; // Переменная ошибок
typedef List Stack;

/* Инициализация стека */
void InitStack(Stack *s, unsigned sizeMem) {
    InitList(s, sizeMem);
}

/* Поместить элемент в стек */
void PutStack(Stack *s, baseType E) {
    PutList(s, E);
}

/* Извлечь элемент из стека */
void GetStack(Stack *s, baseType *E) {
    if (s->N == 0) {
        stackError = stackUnder;
    }
    EndPtr(s);
    GetList(s, E);
}

// Проверка: стек пуст?
int EmptyStack(Stack s) {
    return isEmpty(&s);
}

/* Прочитать элемент из вершины стека */
void ReadStack(Stack *s, baseType *E) {
    if (s->N == 0) {
        stackError = stackUnder;
    }
    EndPtr(s);
    ReadList(s, E);
}

// Уничтожить стек
void DoneStack(Stack *s) {
    if (!s) {
        listError = listNotMem;
        return;
    }
    if (s->N == 0) {
        listError = listOk;
        return;
    }
    for (int i = s->N - 1; i >= 0; ++i) {
        delete[] (char *) s->PMemList[i];
    }
    s->N = 0;
    s->ptr = 0;
}

#endif //LESSONS_STACK_MY_H
