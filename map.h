#ifndef LESSONS_MAP_H
#define LESSONS_MAP_H
#include "lab5_asd.h"
#include <fstream>
const int tableOk = 0;
const int tableNotMem = 1;
const int tableUnder = 2;
typedef void* T_Key;
typedef List Table;
int tableError;

typedef int (*func)(void*, void*);
int compareStr(void* a, void* b){
    char* k_a = *(char**)a;
    char* k_b = *(char**)b;
    if (!k_a || !k_b) return 0;
    return strcmp(k_a,k_b);
}

void InitTable(Table *T, unsigned SizeMem){
    InitList(T,SizeMem);
    tableError = listError;
}

bool EmptyTable(Table *T){
    return isEmpty(T);
}

int PutTable(Table *T, void *E, func f){
    if(T == nullptr){
        tableError = tableNotMem;
        return 0;
    }
    if(Index < T->N +1){
        tableError = tableNotMem;
        return 0;
    }
    BeginPtr(T);
    int i = 0;
    while (i < T->N){
        if(f(T->PMemList[i], E) == 0){
            return 0;
        }if(f(T->PMemList[i], E) == -1) {
            MovePtr(T);
        }else{
            break;
        }
        i++;
    }
    for (unsigned int j = T->N; j > T->ptr; --j) {
        T->PMemList[j] = T->PMemList[j - 1];
    }
    T->PMemList[T->ptr] = new char[T->sizeMem];
    if( T->PMemList[T->ptr] == nullptr){
        tableError = tableNotMem;
        return 0;
    }
    memcpy(T->PMemList[T->ptr],E,T->sizeMem);
    T->N++;
    T->ptr = 0;
    tableError = tableOk;
    return 1;

}
/* Исключение элемента. Возвращает 1 , если элемент с ключем Key  был в таблице, иначе — 0 */
int GetTable(Table *T, void *E, T_Key Key, func f) {
    if(T == nullptr || EmptyTable(T)){
        tableError = tableUnder;
        return 0;
    }
    int i = 0;
    bool flag = false;
    while (i < T->N){
        if(f(T->PMemList[i],Key) == 0){
            flag = true;
            break;
        }
        i++;
    }
    if(flag){
        memcpy(E,(*T).PMemList[i],T->sizeMem);
        delete[] *(char**)T->PMemList[i];
        delete[] (char*)T->PMemList[i];
        for (int j = i; j < T->N-1; ++j) {
            T->PMemList[j] = T->PMemList[j +1];
        }
        tableError = tableOk;
        T->N--;
        return 1;
    }
    tableError = tableUnder;
    return 0;
}

/* Чтение элемента. Возвращает 1 , если элемент с ключем Key есть в таблице, иначе — 0 */
int ReadTable(Table *T, void *E, void* Key, func f) {
    if(!T || EmptyTable(T)){
        tableError = tableUnder;
        return 0;
    }
    int i = 0;
    bool flag = false;
    while (i < T->N){
        if(f(T->PMemList[i],Key) == 0){
            flag = true;
            break;
        }
        i++;
    }
    if(flag){
        memcpy(E,T->PMemList[i],T->sizeMem);
        tableError = tableOk;
        return 1;
    }
    tableError = tableUnder;
    return 0;
}
int WriteTable(Table *T, void *E, T_Key Key, func f) {
    if(!T || EmptyTable(T)){
        tableError = tableUnder;
        return 0;
    }
    int i = 0;
    while (i < T->N){
        if(f(T->PMemList[i],Key) == 0){
            memcpy(T->PMemList[i],E,T->sizeMem);
            tableError = tableOk;
            return 1;
        }
        i++;
    }
    tableError = tableUnder;
    return 0;
}
void DoneTable(Table *T) {
    DoneList(T);
    tableError = listError;
}

void print(Table* t){
    for (unsigned int i = 0; i < t->N; ++i) {
        std::cout<<*(char**)t->PMemList[i]<<" ";
    }
}

bool contains(Table* t, const char* s) {
    char* key = const_cast<char*>(s);
    char* found = nullptr;
    return ReadTable(t, &found, &key, compareStr) == 1;
}

bool isWorkWord(const char* s, Table* workWords) {
    return contains(workWords, s);
}
bool isSymbol(const char* s, Table* symbols) {
    return contains(symbols, s);
}
bool isIdentifierToken(const std::string& tok, Table* symbols, Table* workWords) {
    if (tok.empty()) return false;
    unsigned char c0 = (unsigned char)tok[0];
    if (std::isdigit(c0)) return false;
    if (contains(workWords, tok.c_str())) return false;
    if (contains(symbols, tok.c_str())) return false;
    return true;
}
void res1(const std::string& line, Table* symbols, Table* workWords) {
    std::string tok;
    auto flush = [&]() {
        if (tok.empty()) return;
        if (isIdentifierToken(tok, symbols, workWords)) {
            std::cout << tok << "\n";
        }
        tok.clear();
    };
    for (char ch : line) {
        unsigned char uch = (unsigned char)ch;
        if (std::isspace(uch)) {
            flush();
            continue;
        }
        char sep[2] = { ch, '\0' };
        if (contains(symbols, sep)) {
            flush();
            continue;
        }
        tok.push_back(ch);
    }
    flush();
}
int res(Table* symbols,Table* work_words){
    std::fstream file_text("D:\\study\\oop\\lessons\\cod");
    if(!file_text.is_open()){
        std::cerr<<"ошибка открытия файла"<<std::endl;
        return 1;
    }
    std::string line;
    while (std::getline(file_text,line)){
        res1(line,symbols,work_words);
    }
    file_text.close();
    return 1;
}
#endif //LESSONS_MAP_H
