
#ifndef LESSONS_LAB4_ASD_H
#define LESSONS_LAB4_ASD_H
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
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <iomanip>
//bool isValueInArray(int *a,int size,int value){
//    if(size == 0){
//        return false;
//    }
//    for (int i = 0; i < size; ++i) {
//        if(a[i] == value){
//            return true;
//        }
//    }
//    return false;
//}
//bool countComporisons(int *a,int size,int value){
//    if(size == 0){
//    return false;
//    }
//    if(a[size-1] ==value){
//        return true;
//    }
//    a[size-1] = value;
//    int i = 0;
//    while (a[i] != value){
//        i++;
//    }
//    if(i != size){
//        return true;
//    }
//    return false;
//}
//bool binSearch(int* a,int size,int value){
//    int l = 0;
//    int r = size-1;
//    while (l <= r){
//        int m = (l +r)/2;
//        if(a[m] == value){
//            return true;
//        }else if(a[m] > value){
//            r = m -1;
//        }else{
//            l = m +1;
//        }
//    }
//    return false;
//}
//bool blockSearch(int* a,int size,int value,int n){
//    for (int i = n; i < size; i+=n) {
//        if(a[i] >=value){
//            for (int j = i - n; j <= i; ++j) {
//                if(value == a[j]){
//                    return true;
//                }
//            }
//        }
//    }
//    return false;
//}
//bool fastLinearSearch(int* a,int size,int val){
//    for (int i = 0; i < size; ++i) {
//        if(a[i] == val){
//            return true;
//        }else if(a[i] > val){
//            break;
//        }
//    }
//    return false;
//}
int countComporisons1(int *a,int size,int value){
    int count = 0;
    if(size == 0){
        count+=1;
        return count;
    }
    for (int i = 0; i < size; ++i) {
        count+=2;
        if(a[i] == value){
            return count;
        }
    }
    return count;
}
int countComporisons2(int *a, int size, int value){
    int count = 0;
    if(size == 0){
        count++;
        return count;
    }
    int d = a[size-1];
    a[size-1] = value;
    int i = 0;
    while (a[i] != value){
        count++;
        i++;
    }
    a[size -1] = d;
    count++;
    if(i != size-1){
        return count;
    }

    return count;
}
int countComporisons3(int* a,int size,int value){
    int count = 0;
    int l = 0;
    int r = size-1;
    while (l <= r){
        count++;
        int mid = (l +r)/2;
        count++;
        if(a[mid] == value){
            return count;
        }else if(a[mid] > value){
            count++;
            r = mid -1;
        }else{
            count++;
            l = mid +1;
        }
    }
    return count;
}

int countComporisons4(int* a,int size,int value){
    int n = (int)sqrt(size);
    int count = 0;
    for (int i = n; i < size; i+=n) {
        count+=3;
        if(a[i] >=value||(a[size -1] > value && i +n > size -1)){
            count++;
            for (int j = i - n; j <= std::min(i + n,size); ++j) {
                count+=2;
                if(value == a[j]){
                    return count;
                }
            }
        }
    }
    return count;
}
int countComporisons5(int* a,int size,int val){
    int count = 0;
    for (int i = 0; i < size; ++i) {
        count+=2;
        if(a[i] == val){
            return count;
        }
        count++;
        if(a[i] > val){
            break;
        }
    }
    return count;
}
int* generateArrayRandom(int size){
    int *a = new int[size];
    for (int i = 0; i < size; ++i) {
        a[i] = rand()%10000 +1;
    }
    return a;
}
int* generateArrayOrdered(int size){
    int *a = new int[size];
    for (int i = 0; i < size; ++i) {
        a[i] = i;
    }
    return a;
}
void printTime(int **a,int *sizes,int *value,int (*findFunc)(int*,int,int)){
    for (int i = 0; i < 9; ++i) {
        auto start = std::chrono::steady_clock::now();
        for (int j = 0; j < 1000; ++j) {
            findFunc(a[i],sizes[i],value[i]);
        }
        auto end =  std::chrono::steady_clock::now();
        std::chrono::duration<double>  res =end - start;
        std::cout<<std::fixed << std::setprecision(9)<<res.count()<<'|';
    }
    std::cout<<'\n';
}

void printComparisons(int **a,int *sizes,int *value,int (*findFunc)(int*,int,int)){
    for (int i = 0; i < 9; ++i) {
        std::cout<<findFunc(a[i],sizes[i],value[i])<<',';

    }
    std::cout<<'\n';
}
int averageComparisons(int *a, int size, int (*findFunc)(int*, int, int)) {
    long long total = 0; // чтобы не переполнить
    for (int i = 0; i < size; ++i) {
        total += findFunc(a, size, a[i]);
    }
    return static_cast<int>(total / size);
}
srand(time(0));
int size = 500  ;
int *sizes_a = new int[9];
int** a = new int*[9];
for (int i = 0; i < 9; ++i) {
a[i] = generateArrayRandom(size);
sizes_a[i]= size;
size += 500;
}
int size1 = 500;
int** b = new int*[9];
for (int i = 0; i < 9; ++i) {
b[i] = generateArrayOrdered(size1);
size1 += 500;
}
int *value_a = new int[9];
int *value_b= new int[9];
int j = 0;
for (int i = 500; i < 5000; i+=500){
value_a[j] = a[j][i-1];
value_b[j] = b[j][i-1];
j++;
}
//    for (int i = 0; i < 9; ++i) {
//        int avg1 = averageComparisons(a[i], sizes_a[i], countComporisons1);
//        int avg2 = averageComparisons(a[i], sizes_a[i], countComporisons2);
//        int avg3 = averageComparisons(b[i], sizes_a[i], countComporisons3);
//        int avg4 = averageComparisons(b[i], sizes_a[i], countComporisons4);
//        int avg5 = averageComparisons(b[i], sizes_a[i], countComporisons5);
//
//        std::cout << "size=" << sizes_a[i]
//                  << " | avg1=" << avg1
//                  << " | avg2=" << avg2
//                  << " | avg3=" << avg3
//                  << " | avg4=" << avg4
//                  << " | avg5=" << avg5
//                  << '\n';
//    }
printComparisons(a,sizes_a,value_a,countComporisons1);
printComparisons(a,sizes_a,value_a,countComporisons2);
printComparisons(b,sizes_a,value_b,countComporisons3);
printComparisons(b,sizes_a,value_b,countComporisons4);
printComparisons(b,sizes_a,value_b,countComporisons5);
for (int i = 0; i < 9; ++i) {
delete[]a[i];
}
delete[] a;
for (int i = 0; i < 9; ++i) {
delete[]b[i];
}
delete[] b;
#endif //LESSONS_LAB4_ASD_H
