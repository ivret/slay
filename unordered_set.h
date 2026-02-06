
#ifndef LESSONS_UNORDERED_SET_H
#define LESSONS_UNORDERED_SET_H
#include <stdint.h>
#include <assert.h>
#include <memory.h>
#include <stdio.h>
#include <stdbool.h>
#include "bitset.h"

typedef struct unordered_array_set {
    int *data;     // элементы множества
    size_t size;   // количество элементов в множестве
    size_t capacity;  // максимальное количество элементов в множестве
} unordered_array_set;

// возвращает пустое множество для capacity элементов
unordered_array_set unordered_array_set_create(size_t capacity){
    unordered_array_set b;
    b.data = (int*) malloc(capacity*sizeof (int));
    if(b.data == NULL){
        b.size = 0;
        b.capacity = 0;
    }
    b.size = 0;
    b.capacity = capacity;
    return b;
}

// возвращает множество, состоящее из элементов массива a размера size
unordered_array_set unordered_array_set_create_from_array(const int *a, size_t size){
    unordered_array_set b = unordered_array_set_create(size+1);
    b.size = size;
    for (int i = 0; i < size; ++i) {
        b.data[i] = a[i];
    }
    return b;
}

// возвращает позицию элемента в множестве,
// если значение value имеется в множестве set, иначе - n
size_t unordered_array_set_in(unordered_array_set set, int value){
    if(set.size == 0){
        return set.size;
    }
    int j = 0;
    for (int i = 0; i < set.size; ++i) {
        if(set.data[i] == value){
            return i;
        }
    }
    return set.size;
}

// возвращает позицию элемента в множестве,
// если значение value имеется в множестве set, иначе - n
size_t unordered_array_set_isSubset(unordered_array_set subset,
                                    unordered_array_set set);

// возвращает значение 'истина', если элементы множеств set1 и set2 равны
// иначе - 'ложь'
bool any(unordered_array_set& set,int val){
    for (int i = 0; i < set.size; ++i) {
        if(set.data[i] == val){
            return true;
        }
    }
    return false;
}
bool unordered_array_set_isEqual(unordered_array_set set1, unordered_array_set set2){
    if(set1.size != set2.size){
        return false;
    }
    for (int i = 0; i < set2.size; ++i) {
        if(!any(set1,set2.data[i])){
            return false;
        }
    }
    return true;
}

// возбуждает исключение, если в множество по адресу set
// нельзя вставить элемент
void unordered_array_set_isAbleAppend(unordered_array_set *set){
    if(set == NULL){
        fprintf(stderr,"не валидный указатель");
        exit(EXIT_FAILURE);
    }
    if(set->size > set->capacity|| set->capacity == 0){
        fprintf(stderr,"маленькая вместимость");
        exit(EXIT_FAILURE);
    }
    if(set->data == NULL){
        fprintf(stderr,"память не выделена");
        exit(EXIT_FAILURE);
    }
}

// добавляет элемент value в множество set
void unordered_array_set_insert(unordered_array_set *set, int value){
    unordered_array_set_isAbleAppend(set);
    set->data[set->size] = value;
    set->size++;

}

// удаляет элемент value из множества set
void unordered_array_set_deleteElement(
        unordered_array_set *set, int value
){
    if(set->size == 0){
        return;
    }
    int pos = -1;
    for (int i = 0; i < set->size; ++i) {
       if(set->data[i] == value){
           pos = i;
       }
    }
    if(pos == -1){
        return;
    }
    for (int i = pos; i < set->size - 1; ++i) {
        set->data[i] = set->data[i+1];
    }
    set->size-=1;
}

// возвращает объединение множеств set1 и set2
unordered_array_set unordered_array_set_union(
        unordered_array_set set1, unordered_array_set set2
){
    unordered_array_set res = unordered_array_set_create(set1.capacity + set2.capacity);
    for (int i = 0; i < set1.size; ++i) {
        unordered_array_set_insert(&res,set1.data[i]);
        res.size++;
    }
    for (int i = 0; i < set2.size; ++i) {
        if(!any(set1,set2.data[i])){
            unordered_array_set_insert(&res,set1.data[i]);
        }
    }
    return res;

}

// возвращает пересечение множеств set1 и set2
unordered_array_set unordered_array_set_intersection(
        unordered_array_set set1, unordered_array_set set2
){
    unordered_array_set res = unordered_array_set_create(set1.capacity);
    for (int i = 0; i < set1.size; ++i) {
        if(any(set2,set1.data[i])){
            unordered_array_set_insert(&res,set1.data[i]);
        }
    }
    return res;
}

// возвращает разность множеств set1 и set2
unordered_array_set unordered_array_set_difference(
        unordered_array_set set1, unordered_array_set set2
){
    unordered_array_set res = unordered_array_set_create(set1.capacity);
    for (int i = 0; i < set1.size; ++i) {
        if(!any(set2,set1.data[i])){
            unordered_array_set_insert(&res,set1.data[i]);
        }
    }
    return res;
}

// возвращает дополнение до универсума множества set
unordered_array_set unordered_array_set_complement(
        unordered_array_set set, unordered_array_set universumSet
){
    unordered_array_set res = unordered_array_set_create(universumSet.capacity);
    for (int i = 0; i < universumSet.size; ++i) {
        if(!any(set,universumSet.data[i])){
            unordered_array_set_insert(&res,universumSet.data[i]);
        }
    }
    return res;
}

// возвращает симметрическую разность множеств set1 и set2
unordered_array_set unordered_array_set_symmetricDifference(
        unordered_array_set set1, unordered_array_set set2
){
    unordered_array_set res  = unordered_array_set_create(set1.capacity + set2.capacity);
    for (int i = 0; i < set1.size; ++i) {
        if(!any(set2,set1.data[i])){
            unordered_array_set_insert(&res,set1.data[i]);
        }
    }
    for (int i = 0; i < set2.size; ++i) {
        if(!any(set1,set2.data[i])){
            unordered_array_set_insert(&res,set2.data[i]);
        }
    }
    return res;
}

// вывод множества set
void unordered_array_set_print(unordered_array_set set){
    for (int i = 0; i < set.size; ++i) {
        printf("%d ",set.data[i]);
    }
}

// освобождает память, занимаемую множеством set
void unordered_array_set_delete(unordered_array_set* set){
    free(set->data);
    set->data = NULL;
    set->size = 0;
    set->capacity = 0;
}

#endif //LESSONS_UNORDERED_SET_H
