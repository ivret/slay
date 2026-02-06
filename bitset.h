

#ifndef LESSONS_BITSET_H
#define LESSONS_BITSET_H
#include <stdint.h>
#include <stdbool.h>
#include <cstdio>

typedef struct bitset {
    uint32_t values; // множество
    uint32_t maxValue; // максимальный элемент универсума
} bitset;

// возвращает пустоемножество c универсумом 0, 1,..., maxValue
bitset bitset_create(unsigned maxValue){
    bitset b;
    b.values = 0;
    b.maxValue = maxValue;
    return b;
}

// возвращает значение ’истина’, если значение value имеется в множестве set
// иначе- ’ложь’
bool bitset_in(bitset set, unsigned int value){
    if(set.maxValue < value){
        return false;
    }
    return (set.values  &(1U << value))!=0;
}

// возвращает значение ’истина’, если множества set1 и set2 равны
// иначе- ’ложь’
bool bitset_isEqual(bitset set1, bitset set2){
    return (set1.values == set2.values);
}

// возвращает значение ’истина’ если множество subset
// является подмножеством множества set, иначе- ’ложь’.
bool bitset_isSubset(bitset subset, bitset set){
    return (subset.values&set.values) == subset.values;
}

// добавляет элементvalue в множество set
void bitset_insert(bitset *set, unsigned int value){
    set->values|= (1<<value);
}

// удаляет элемент valueизмножества set
void bitset_deleteElement(bitset *set, unsigned int value){
    set->values &= ~(1<<value);
}

// возвращает объединение множеств set1 и set2
bitset bitset_union(bitset set1, bitset set2){

    bitset b;
    b.values =  set1.values | set2.values;
    b.maxValue =  (set1.maxValue > set2.maxValue)? set1.maxValue:set2.maxValue;
    return b;
}

// возвращает пересечение множеств set1 и set2
bitset bitset_intersection(bitset set1, bitset set2){
    bitset b;
    b.values =  set1.values & set2.values;
    b.maxValue =  (set1.maxValue < set2.maxValue)? set1.maxValue:set2.maxValue;
    return b;
}

// возвращает разность множеств set1 и set2
bitset bitset_difference(bitset set1, bitset set2){
    bitset b;
    b.values =  set1.values & ~set2.values;
    b.maxValue =  set1.maxValue;
    return b;
}

// возвращает симметрическую разность множеств set1и set2
bitset bitset_symmetricDifference(bitset set1, bitset set2){
    bitset b;
    b.values =  set1.values ^ set2.values;
    b.maxValue =  (set1.maxValue > set2.maxValue)? set1.maxValue:set2.maxValue;
    return b;
}
// возвращает дополнение до универсума множества set
bitset bitset_complement(bitset set){
    bitset b;
    bitset mask ;
    mask.values = (1<<(set.maxValue+1))-1;
    b.values = mask.values&(~set.values);
    b.maxValue = set.maxValue;
    return b;
}

// вывод множества set
void bitset_print(bitset set){
    for (int i = 0; i < set.maxValue; ++i) {
        if(set.values&(1<<i)){
            printf("%d",i);
        }
    }
}
#endif //LESSONS_BITSET_H
