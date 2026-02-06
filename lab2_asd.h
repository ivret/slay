//
// Created by Иван on 30.10.2025.
//

#ifndef LESSONS_LAB2_ASD_H
#define LESSONS_LAB2_ASD_H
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
//#include "lab12.h"
#include <cstddef>

#define STR_OK 0
#define STR_ERR_NULL_POINTER -1
#define STR_ERR_INVALID_INDEX -2
#define STR_ERR_OUT_OF_BOUNDS -3
#define STR_ERR_MEMORY_ALLOCATION -4
int StrError;
struct Str {
    char s[1024];
    unsigned  N;// Динамическая длина строки
};

using string1 = Str*;

//запись из строки
void WriteToStr(string1 st, char* s){
    if(s == nullptr || st == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }
    unsigned int size = strlen(s);
    if( size >= 1024){
        StrError = STR_ERR_OUT_OF_BOUNDS;
        return;
    }
    for (int i = 0; i < size; ++i) {
        st->s[i] = s[i];
    }
    st->s[size] = '\0';
    st->N = size;
    StrError = STR_OK;

}
void WriteFromStr(char* s, string1 st){
    if(s == nullptr || st == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }
    if( st->N >= 1024){
        StrError = STR_ERR_OUT_OF_BOUNDS;
        return;
    }
    for (int i = 0; i < st->N; ++i) {
        s[i] = st->s[i];
    }
    s[st->N] = '\n';
    StrError = STR_OK;
}
void InputStr(string1 st){
    if(st == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }
    std::cin.getline(st->s,1024);
    st->N = strlen(st->s);
    StrError = STR_OK;
}
void OutputStr(string1 st){
    if(st == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }
    for (int i = 0; i < st->N; ++i) {
        std::cout<<st->s[i];
    }
    StrError = STR_OK;
}
bool Comp(string1 s1, string1 s2){
    if(s1 == nullptr|| s2 == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return false;
    }
    if(s1->N != s2->N){
        return false;
    }
    for (int i = 0; i < s1->N; ++i) {
        if(s1->s[i] != s2->s[i]){
            return false;
        }
    }
    return true;
}
void Delete(string1 s, unsigned Index, unsigned Count){
    if(s == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }

    if(s->N < Index + Count){
        StrError = STR_ERR_INVALID_INDEX;
        return;
    }

    unsigned j = 0;
    while (s->N >= j + Index + Count) {
        s->s[j + Index] = s->s[j + Index + Count];
        j++;
    }
    s->s[j + Index] = '\0';
    StrError = STR_OK;
}
void Insert(string1 Subs, string1 s, unsigned Index) {
    if (s == nullptr || Subs == nullptr) {
        StrError = STR_ERR_NULL_POINTER;
        return;
    }

    if (Subs->N + s->N > 1024) {
        StrError = STR_ERR_MEMORY_ALLOCATION;
        return;
    }

    if (Index > s->N) {
        StrError = STR_ERR_INVALID_INDEX;
        return;
    }

    unsigned size1 = s->N - 2;
    s->N = Subs->N + s->N - 1;

    std::cout << size1 << s->N;

    for (unsigned i = s->N - 1; i > size1 - Index + 1; i--) {
        std::cout<< i;
        s->s[i-1] = s->s[size1--];
    }
    for (int i = 0; i < s->N; ++i) {
        std::cout<<s->s[i];
    }
    int j = 0;
    for (unsigned i = Index - 1; i < Subs->N + Index -2; ++i) {
        s->s[i] = Subs->s[j];
        j++;
    }

    s->s[s->N] = '\0';
    StrError = STR_OK;
}

void Concat(string1 s1, string1 s2, string1 srez){
    if(s1 == nullptr|| s2 == nullptr || srez == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }

    srez->N = s1->N + s2->N;
    for (int i = 0; i < s1->N-1; ++i) {
        srez->s[i] = s1->s[i];
    }
    for (int i = 0; i < s2->N-1; ++i) {
        srez->s[i + s1->N-1] = s2->s[i];
    }
    srez->s[srez->N] = '\0';
}
void Copy(string1 s, unsigned Index, unsigned Count, string1 Subs){
    if(s == nullptr || Subs == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return;
    }
    if(Index > s->N){
        StrError = STR_ERR_INVALID_INDEX;
        return;
    }
    Subs->N = Count + 1;
    int j = 0;
    for (unsigned i = Index; i < Count + Index; ++i) {
        Subs->s[j] = s->s[i];
        j++;
    }
    Subs->s[Subs->N] = '\0';
}
unsigned Length(string1 s){
    if(s == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return StrError;
    }
    return s->N-1;
}
unsigned Pos(string1 Subs, string1 s){
    if(s == nullptr || Subs == nullptr){
        StrError = STR_ERR_NULL_POINTER;
        return StrError;
    }
    if(Subs->N-1 > s->N-1){
        StrError = STR_ERR_INVALID_INDEX;
        return StrError;
    }
    int res = 0;
    for (int i = 0; i < s->N-2; ++i) {
        bool flag = true;
        for (int j = i; j < Subs->N -2; ++j) {
            if(Subs->s[j] != s->s[j]){
                flag = false;
                break;
            }
        }
        if(flag){
            res = i;
            break;
        }
    }
    return res;
}
#endif //LESSONS_LAB2_ASD_H
