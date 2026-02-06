
#ifndef LESSONS_LAB8_H
#define LESSONS_LAB8_H
#include "iostream"
#include "cmath"
#include "vector"
void inputArray(int n){
    std::vector<int> a;
    for (int i = 0; i < n; ++i) {
        int element;
        std::cin>>element;
        a.push_back(element);
    }
}
void printArray(std::vector<int> a,int n){
    for (int i = 0; i < n; ++i) {
        std::cout<<a[i]<<" ";
    }
}

void inputArray1(int a[],int n){
    for (int i = 0; i < n; ++i) {
        std::cin>>a[i];
    }
}
void printArray1(std::vector<int> a,int n){
    for (int i = 0; i < n; ++i) {
        std::cout<<a[i]<<" ";
    }
}
int findIndexElement(int x,int a[],int size){
    int i = 0;
    while (a[i] != x && size--){
        i++;
    }
    if(size <= 0){
        return -1;
    }else{
        return i;
    }
}
int findNegativeIndex(int a[],int size){
    int* ptr = a;
    for (int i = 0; i < size; ++i) {
        if(*ptr < 0){
            return i;
        }
        ptr++;
    }
    return -1;
}

bool isEven(int x){
    return (x&1) == 0;
}

bool isNegative(int x){
    return x<0;
}
bool isSimple(int x){
    bool amount = true;
    if(x %2 == 0 ||  x <=1){
        amount = false;
    }

    for (int i = 3; i*i< x; i+=2) {
        if(x % i == 0){
            amount = false;
        }
    }
    return amount;
}
int findIndexPredicate(std::vector<int>& a, bool (*predicate)(int)){
    for (int i = 0; i < a.size(); ++i) {
        if(predicate(a[i])){
            return i ;
        }
    }
    return -1;
}
int findLastEven(std::vector<int>& a,bool (*predicate)(int)){
    for (int i = a.size(); i >= 0; --i) {
        if(predicate(a[i])){
            return i;

        }
    }
    return -1;

}
int findLastPredicate(std::vector<int>& a,bool (*predicate)(int)){
    for (int i = a.size(); i >= 0; i--) {
        if(predicate(a[i])){
            return i;
        }
    }
    return -1;
}
int negativeAmountDigit(std::vector<int>& a){
    int negative_sum = 0;
    for (int i = 0; i < a.size(); ++i) {
        if(isNegative(a[i])){
            negative_sum++;
        }
    }
    return negative_sum;
}
int predicateAmountDigit(std::vector<int>& a,bool (*predicate)(int)){
    int predicate_sum = 0;
    for (int i : a) {
        if(predicate(i)){
            predicate_sum++;
        }
    }
    return predicate_sum;
}
void printArray(int *a,int size){
    for (int i = 0; i < size; ++i) {
        std::cout<<a[i];
    }
}
void swap(int *a,int *b){
    int t = *a;
    *a = *b;
    *b = t;
}

void reverse(int *a,int size){
    int j =  size-1;
    int i = 0;
    while (j > i) {
        swap(&a[j],&a[i]);
        j--;
        i++;
    }
}
bool isPalindrome(int *a,int size){
    int j =  size-1;
    int i = 0;
    while (j >= i) {
        if(a[i]!= a[j]){
            return false;
        }
        j--;
        i++;
    }
    return true;
}
void swap1(int *a,int *b){
    int t = *a;
    *a = *b;
    *b = t;
}
int man2(int a,int b){
    return a>b?a:b;
}

void selectionSort(int a[],int size){
    for (int i = 0; i < size-1; ++i) {
        int index_min = i;
        for (int j = i+1; j < size; ++j) {
            if(a[index_min] > a[j]){
                index_min = j;
            }
        }
        swap(&a[i],&a[index_min]);
    }
}
int removeNotEven(int a[],int size){
    int i = 0;
    for (int j = 0; j < size-1; ++j) {
        if(isEven(a[j]) ){
            a[i] = a[j];
            i++;
        }
    }
    return i;
}
void insertIndex(int a[],int size,int index,int value,int capacity){
    if(capacity >= size+1){
        for (int i = size++; i >= index; --i) {
            a[i] = a[i-1];
        }
        size++;
        a[index] = value;
    }
}
void pushBask(int a[],int size,int capacity,int value){
    if(capacity > size){
        a[size] = value;
    }
}
void remove(int a[],int size,int index){
    for (int i = index; i < size-1; ++i) {
        a[i] = a[i+1];
    }
    size--;
}
void removeNoOrdered(int a[],int index,int size){
    a[index] = a[size-1];
    size--;
}
void shiftK1(int a[],int k,int size){
    k = k % size;
    std::cout<<k;
    int b[size];
    int j = 0;
    for (int i = k; i < size; ++i) {
        b[j] = a[i];
        j++;
    }

    for (int i = 0; i < k; ++i) {
        b[j] = a[i];
        j++;
    }
    for (int i = 0; i < size; ++i) {
        a[i] = b[i];
    }
}
void shiftK2(int a[],int k,int size) {
    k = k % size;
    int i = 0,j = size-1;
    while (i < j){
        swap1(&a[i],&a[j]);
        i++;
        j--;
    }
    i = 0;
    j = k;
    while (i < j){
        swap(&a[i], &a[j]);
        i++;
        j--;
    }
    i = k+1;
    j = size-1;
    while (i < j){
        swap(&a[i],&a[j]);
        i++;
        j--;
    }
}
int sqrt(int x){
    return x*x;
}
int mod(int x){
    return x>0?x:-x;
}
void forEach(int a[],int size,int (*predicate)(int)){
    for (int i = 0; i < size; ++i) {
        a[i] = predicate(a[i]);
    }
}

bool any(int a[],int size,bool (*predicate)(int)){
    for (int i = 0; i < size; ++i) {
        if(predicate(a[i])){
            return true;
        }
    }
    return false;
}
bool all(int a[],int size,bool (*predicate) (int)){
    for (int i = 0; i < size; ++i) {
        if(!predicate){
            return false;
        }
    }
    return true;
}

bool isPositive(int x){
    return x>0;
}

std::pair<int,int> arraySplit(int a[],int size,bool (*predicate)(int),int b[],int c[]){
    int j = 0;
    int k = 0;
    for (int i = 0; i < size; ++i) {
        bool d = predicate(a[i]);
        if(!d){
            b[j] = a[i];
            j++;
        }else{
            c[k] = a[i];
            k++;
        }
    }
    return {j,k};
}



















#endif //LESSONS_LAB8_H
