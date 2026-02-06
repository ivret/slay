//
// Created by Иван on 07.10.2025.
//

#ifndef LESSONS_LAB11_H
#define LESSONS_LAB11_H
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
int findDigit(int count){
    char symbol;
    std::cin.get(symbol);
    if(symbol == '\n'){
        return count;
    }else{
        if(std::isdigit(symbol)){
            count++;
        }
        return findDigit(count);
    }
}
void to_octal(int n){
    if(n <= 0){
        return;
    }
    to_octal(n);
    std::cout<<n%8;
}
int findN(int n,int q,int a1){
    if(n == 1){
        return a1;
    }else{
        return q*findN(--n,q,a1);
    }
}
int findX(std::vector<int>& v,int x,int i){
    if(x == v[i]){
        return i;
    }else if(x > v[i]){
        return -1;
    }else{
        return findX(v,x,i+1);
    }
}

bool isOrderly(std::vector<int>& v,int i){
    return i +1 >= v.size() || (v[i] >= v[i+1] && isOrderly(v,++i));
}
int findFirstMin(std::vector<int>& v,int i,int index,int min_el){
    if(i >= v.size()){
        return index;
    }
    int el = v[i];
    if(min_el > el){
        index = i;
        min_el = el;
        return findFirstMin(v,i +1,index +1,min_el);
    }else {
        return findFirstMin(v, i + 1, index, min_el);
    }
}
int findMin(std::vector<int>& v){
    if(v.size() < 2){
        return 0;
    }else{
        int min_el = v[0];
        int index = 0;
        return findFirstMin(v,1,index,min_el);
    }
}
bool fib(int a,int b,int f_i1,int f_i2){
    if( b <= f_i1 + f_i2){
        return false;
    }
    if(a+1 == f_i1 + f_i2 && b-1 == f_i1 + f_i2){
        return true;
    }else{
        return fib(a,b,f_i2,f_i1 + f_i2);
    }
}
void printBackwardsText(){
    char symbol;
    std::cin.get(symbol);
    if(symbol == '\n'){
        return;
    }
    printBackwardsText();
    if(!isdigit(symbol)){
        std::cout<<symbol;
    }
}
int findA1(int a_n,int d,int n){
    if(n == 2){
        return a_n - d;
    }else{
        return findA1(a_n,d+3,n-1);
    }
}


void print1(int prev){
    int x;
    std::cin>>x;
    if(x < 0){
        return;
    }
    print1(x);

    std::cout<<(x+prev)/2;

}
void print(){
    int first;
    std::cin>>first;
    if(first < 0){
        return;
    }
    print1(first);
}

int isEven(int x){
    return x%2 == 0;
}
bool any(std::vector<int> &v,int(*predicate)(int),int i){
    if(i >= v.size()){
        return false;
    }
    return predicate(v[i])|| any(v,predicate,i+1);
}
bool all(std::vector<int>&v,int (*predicate)(int),int i){
    if(i >= v.size()){
        return true;
    }
    return predicate(v[i])&& all(v,predicate,i +1);
}
int binSearch(std::vector<int>&v,int x,int l,int r){
    int mid = (l + r)/2;
    if(l > r){
        return -1;
    }
    if(v[mid] == x){
        return mid;
    }
    else if(v[mid] > x){
        return binSearch(v,x,l,mid -1);
    }else{
        return binSearch(v,x,mid +1,r);
    }
}
void swap(int *a,int *b){
    int t = *a;
    *a = *b;
    *b = t;
}
int findMinIndex(std::vector<int>&v,int l){
    if(l >= v.size()){
        return l;
    }
    int min_in = findMinIndex(v,l +1);
    return v[min_in] > v[l]? l:min_in;

}
void selectionSort(std::vector<int>&v,int size,int l){
    if(size >= l){
        return;
    }
    int min_index = findMinIndex(v,l);
    if(min_index != l){
        swap(&v[l],&v[min_index]);
    }
    selectionSort(v,size,l +1);

}
bool isPointInSquare(int x,int y){
    return (x <=1)&& (x >= -1) &&(y <=1)&& (y >= -1) && (abs(x) != abs(y));
}
bool isPointInCircle( double x,double  y,double  xc,double  yc,double  r) {
    return r*r>= (x-xc)*(x-xc) + (y-yc)*(y-yc);
}
void getNumbers() {
    int number;
    scanf("%d",&number);
    if (number == 0)
        return;
    else if(number % 2== 0) {
        printf("%d", number);
        getNumbers();
    } else{
        getNumbers();
        printf("%d", number);
    }
}
int gsd1(int a,int b){
    return b;
}
int gcd(int a, int b) {
    if (b== 0)
        return a;
    else
        return gcd(b, a % b);
}
#endif //LESSONS_LAB11_H
