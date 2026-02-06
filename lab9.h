#ifndef LESSONS_LAB9_H
#define LESSONS_LAB9_H
#include "iostream"
bool linearSearch(int *a,int *b,int size){
    for (int i = 0; i < size-1; ++i) {
        if(*a == b[i]){
            return false;
        }
    }
    return true;
}
bool selectionSort12(int *a,int size){
    for (int i = 0; i < size-1; ++i) {
        if(!linearSearch(a+i,a+i+1,size-i)){
            return false;
        }
    }
    for (int i = 0; i < size; ++i) {
        int min_index = i;
        for (int j = i; j < size; ++j) {
            if(a[min_index] > a[j]){
                min_index = j;
            }
        }
        swap(&a[i],&a[min_index]);
    }
    return true;
}
int getMinIndex(int *a,int size){
    int res = 0;
    for (int i = 1; i <size; ++i) {
        if(a[i] < a[res]){
            res = i;
        }
    }
    return res;
}

static void selectionSortRec1(int *a,int size){
    if(size == 1)
        return;
    else{
        int min_index = getMinIndex(a,size);
        swap(&a[0], &a[min_index]);
        selectionSortRec1(a+1,size-1);
    }
}
int getMaxElementIndex(int *a,int size){
    int max_el = 0;
    for (int i = 0; i < size; ++i) {
        if(a[max_el] < a[i]){
            max_el = i;
        }
    }
    return max_el;
}

int getMinElementIndex(int *a,int size){
    int min_el = 0;
    for (int i = 0; i < size; ++i) {
        if(a[min_el] >= a[i]){
            min_el = i;
        }
    }
    return min_el;
}

void sortRange(int *a,int size){
    int index_min = getMinElementIndex(a,size);
    int index_max = getMaxElementIndex(a,size);
    if(index_min > index_max){
         selectionSortRec1(a+index_max+1,index_min-index_max-1);
    }else{
        selectionSortRec1(a+index_min+1,index_max-index_min-1);
    }
}
bool isOrderedDecreasing(int *a, int size){
    bool is_decreasing = false;
    if(a[0] >= a[1]){
        is_decreasing = true;
    }
    for (int i = 1; i < size-1; ++i) {
        if(a[i] < a[i+1]){
            return false;
        }
    }
    return is_decreasing;
}
bool isOrderedIncreasing(int *a, int size){
    bool is_increasing = false;
    if(a[0] <= a[1]){
        is_increasing = true;
    }
    for (int i = 1; i < size-1; ++i) {
        if(a[i] > a[i+1]){
            return false;
        }
    }
    return is_increasing;
}
double geometricCalculate(int *a,int size){
    double res = 1;
    int n = 0;
    for (int i = 0; i < size; ++i) {
        if(a[i] > 0){
            res*=a[i];
            n++;
        }
    }
    return pow(res,(1.0/n));
}
void mainLogic(int *a,int size){
    if(isOrderedDecreasing(a,size) || isOrderedIncreasing(a,size)){
        std::cout<<"последовательность упорядоченна";
    }
    std::cout<<geometricCalculate(a,size);
}
void sortTailAfterFirstX(int x,int *a,int size){
    int index = 0;
    for (int i = 0; i < size; ++i) {
        if(x == a[i]){
            index = i;
            break;
        }
    }
    selectionSortRec1(a+index,size-index);
}
int uniqueA(int *a,int *b,int *c,int size_a,int size_b){
    selectionSortRec1(a,size_a);
    selectionSortRec1(b,size_b);
    int size_c = 0;
    int i = 0;
    int j = 0;
    while (i < size_a && j < size_b) {
        if(a[i] == b[j - 1]){
            i++;
            continue;
        }
         if(a[i] > b[j]){
            j++;
        }else if(a[i] < b[j]){

            c[size_c] = a[i];
            size_c++;
            i++;
        }else{
            i++;
            j++;
        }
    }
    while (i < size_a){
        c[size_c] = a[i];
        size_c++;
        i++;
    }
    return size_c;
}

int findNegativeElementIndexLast(int *a,int size){
    int index = 0;
    while (index < size && a[index] < 0){
        index++;
    }
    return index;
}
void sortBySigOrdered(int *a,int size){
    selectionSortRec1(a,size);
    int index_negative_end = findNegativeElementIndexLast(a,size);
    reverse(a,index_negative_end);
}

void findDiapasonX(int *a,int size,int &dip1,int &dip2,int x) {
    int previous_el_x = INT_MIN;
    int after_el_x = INT_MAX;
    for (int i = 0; i < size; ++i) {
        if (a[i] == x) {
            std::cout << "x-элемент последовательности";
            return;
        }
        if (a[i] < x) {
            if (previous_el_x <= a[i]) {
                previous_el_x = a[i];
            }

        }
        if (a[i] > x) {
            if (after_el_x >= a[i]) {
                after_el_x = a[i];
            }
        }
        dip1 = previous_el_x;
        dip2 = after_el_x;
    }
}

int getUniqueArray(int a[],int size){
    selectionSortRec1(a,size);
    int res_size = 0;
    bool flag = true;
    for (int i = 0; i < size-1; ++i) {
        if(a[i] == a[i+1]){
            flag = false;
        }
        if(a[i] != a[i +1] && flag){
            a[res_size] = a[i];
            res_size++;
        }
        if(a[i] != a[i +1]){
            flag = true;
        }
    }
    if(a[size -1] != a[size-2]){
        a[res_size] = a[size-1];
        res_size++;
    }
    if(res_size == 0){
        std::cout<<"последовательность пуста";
    }
    return res_size;
}

bool isGeometricProgression(int a[],int size){
    selectionSortRec1(a,size);
    for (int i = 0; i +2 < size; ++i) {
        if(a[i+1] / a[i] != a[i+2] / a[i+1])
            return false;
    }
    return true;
}
bool isGeometricProgression1(int a[],int size){
    selectionSortRec1(a,size);
    int cof = a[1]/a[0];
    int res = 1;
    for (int i = 1; i < size; ++i) {
        if(a[i] / res != cof){
                return false;
        }
        res*=cof;
    }
    return true;
}
//Найтисуммучетныхцифрэлементовмассиваизположительныхчисел
int digitSumEven(int x){
    int sum = 0;
    while (x){
        int remains = x%10;
        if(isEven(remains)){
            sum += remains;
        }
        x /=10;
    }
    return sum;
}
int sumEvenDigitIsPositive(int a[],int size){
    int res = 0;
    for (int i = 0; i < size; ++i) {
        if(a[i] > 0){
            res += digitSumEven(a[i]);
        }
    }
    return res;
}



















































#endif //LESSONS_LAB9_H
