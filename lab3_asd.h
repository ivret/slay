////
//// Created by Иван on 04.11.2025.
////
//
//#ifndef LESSONS_LAB3_ASD_H
//#define LESSONS_LAB3_ASD_H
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

void insertSort(std::vector<int>& s) {
    for (int i = 1; i < s.size(); ++i) {
        int value = s[i];
        int j = i;
        while (j > 0 && s[j - 1] > value) {
            s[j] = s[j - 1];
            --j;
        }
        s[j] = value;
    }
}
int findMinIndex(std::vector<int> &s,int start){
    int res = start;
    for (int i = start; i < s.size(); ++i) {
        if(s[res] > s[i]){
            res = i;
        }
    }
    return res;
}
void swap(int* a,int *b){
    int t = *a;
    *a = *b;
    *b = t;
}

void selectionSort(std::vector<int> &s){
    for (int i = 0; i < s.size(); ++i) {
        int res = findMinIndex(s,i);
        swap(&s[i],&s[res]);
    }
}
void bubbleSort(std::vector<int> &s){
    for (int i = 0; i < s.size()-1; ++i) {
        for (int j = 0; j < s.size() - i -1; ++j) {
            if(s[j] > s[j+1]){
                swap(&s[j],&s[j+1]);
            }
        }
    }
}
void bubbleSort1(std::vector<int> &s){
    for (int i = 0; i < s.size()-1; ++i) {
        bool flag = true;
        for (int j = 0; j < s.size() - i -1; ++j) {
            if(s[j] > s[j+1]){
                swap(&s[j],&s[j+1]);
                flag = false;
            }
        }
        if(flag){
            break;
        }
    }
}
void bubbleSort2(std::vector<int> &s){
    int end = s.size()-1;
    while (end > 0){
        int lastSwap = 0;
        for (int j = 0; j < end; ++j) {
            if(s[j] > s[j+1]){
                lastSwap = j;
                swap(&s[j],&s[j+1]);
            }
        }
        end = lastSwap;
    }
}
void shellSort(std::vector<int> &s){
    int d = s.size()/2;
    while (d > 0) {
        for (int i = d; i < s.size(); ++i) {
            int value = s[i];
            int j = i;
            while (j >= d && s[j - d] > value) {
                s[j] = s[j - d];
                j -= d;
            }
            s[j] = value;
        }
        d /=2;
    }
}
void chellSort1(std::vector<int>& s){
    int d = s.size()/2;
    while (d > 0){
        for (int j = d; j < s.size(); ++j) {
            int i = j;
            int val = s[j];
            while (i >= d && val < s[i-d]){
                s[i] = s[i - d];
                i -= d;
            }
            s[i] = val;
        }
        d = d/2;
    }
}
int findRightIndex(std::vector<int>& s, int l,int r){
    int mid = s[(l + r)/2];
    int i = l;
    int j = r;
    while (true){
        while (i <= r && s[i] < mid){
            i++;
        }
        while (j >= l && s[j] > mid){
            j --;
        }
        if(j <= i){
            return j;
        }
        swap(&s[i],&s[j]);
        i++;
        j--;
    }
}
void hoarSort(std::vector<int>& s, int l,int r){
    if(l < r){
        int p = findRightIndex(s,l,r);
        hoarSort(s,l,p);
        hoarSort(s,p +1,r);
    }
}
inline int getLeftIndex(int parent_index){
    return parent_index*2 +1;
}
inline int getRightIndex(int parent_index){
    return parent_index*2 + 2;
}
void getTree(std::vector<int>& s){
    int size = s.size();
    while (size > 1){
        size/=2;
        for (int i = 0; i < size; ++i) {
            int child_left_index = getLeftIndex(i);
            int child_right_index = getRightIndex(i);
            if(child_left_index < s.size() && s[child_left_index] > s[i]){
                swap(&s[child_left_index],&s[i]);
            }if(child_right_index < s.size() && s[child_right_index] > s[i]){
                swap(&s[child_right_index],&s[i]);
            }
        }
    }
}
void heapSort(std::vector<int>&s){
    getTree(s);
    int size = s.size();
    while (size >1) {
        swap(&s[--size],&s[0]);
        int current_index = 0;
        while (getLeftIndex(current_index) < size){
            int max_index = getLeftIndex(current_index);
            if(max_index+1 < size && s[max_index] < s[max_index+1]){
                max_index++;
            }
            if(s[current_index] < s[max_index]){
                swap(&s[current_index],&s[max_index]);
                current_index = max_index;
            }else{
                break;
            }
        }
    }
}

void generateRandom(std::vector<std::vector<int>> &s){
    srand(time(0));
    for (auto& i:s) {
        for(auto& j:i){
            j =rand() % 100 + 1;
        }
    }
}
void generateBackwardOrdered(std::vector<std::vector<int>> &s){
    for (auto& i:s) {
        int k = i.size()-1;
        for (auto &j: i) {
            j = k--;
        }
    }
}
void generateOrdered(std::vector<std::vector<int>> &s){
    for (auto& i:s) {
        for (auto &j: i) {
            for (int k = 0; k < i.size(); ++k) {
                j = k;
            }
        }
    }
}

void printTime(std::vector<std::vector<int>> s, const std::function<void(std::vector<int>&)>& sortFunc){

    for(auto vec:s){
        auto start = std::chrono::steady_clock::now();
        sortFunc(vec);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> res = end -  start;
        std::cout<<std::fixed << std::setprecision(9)<<res.count()<<'|'<<' ';
    }
    std::cout<<'\n';
}
//SetConsoleOutputCP(CP_UTF8);
//std::vector<int> s1(500);
//std::vector<int> s2(1000);
//std::vector<int> s3(1500);
//std::vector<int> s4(2000);
//std::vector<int> s5(2500);
//std::vector<int> s6(3000);
//std::vector<int> s7(3500);
//std::vector<int> s8(4000);
//std::vector<int> s9(4500);
//std::vector<std::vector<int>> s {s1,s2,s3,s4,s5,s6,s7,s8,s9};
//generateRandom(s);
//
//for (int i = 1; i <= 9; ++i) {
//std::cout<<i*500<<"        |";
//}std::cout<<"                                                      рандомный";
//std::cout<<'\n';
//auto sortWrapper1 = [](std::vector<int> vec) {
//    insertSort(vec);
//};
//auto sortWrapper2 = [](std::vector<int> vec) {
//    selectionSort(vec);
//};
//auto sortWrapper3 = [](std::vector<int> vec) {
//    bubbleSort1(vec);
//};
//auto sortWrapper4 = [](std::vector<int> vec) {
//    bubbleSort2(vec);
//};
//auto sortWrapper5 = [](std::vector<int> vec) {
//    chellSort1(vec);
//};
//auto sortWrapper6 = [](std::vector<int> vec) {
//    hoarSort(vec, 0, vec.size() - 1);
//};
//auto sortWrapper7 = [](std::vector<int> vec) {
//    heapSort(vec);
//};
//printTime(s,sortWrapper1);
//printTime(s,sortWrapper2);
//printTime(s,sortWrapper3);
//printTime(s,sortWrapper4);
//printTime(s,sortWrapper5);
//printTime(s,sortWrapper6);
//printTime(s,sortWrapper7);
//
//generateOrdered(s);
//std::cout<<"                                                      упорядоченный";
//std::cout<<'\n';
//auto sortWrapper1_ = [](std::vector<int> vec) {
//    insertSort(vec);
//};
//auto sortWrapper2_ = [](std::vector<int> vec) {
//    selectionSort(vec);
//};
//auto sortWrapper3_ = [](std::vector<int> vec) {
//    bubbleSort1(vec);
//};
//auto sortWrapper4_ = [](std::vector<int> vec) {
//    bubbleSort2(vec);
//};
//auto sortWrapper5_ = [](std::vector<int> vec) {
//    chellSort1(vec);
//};
//auto sortWrapper6_ = [](std::vector<int> vec) {
//    hoarSort(vec, 0, vec.size() - 1);
//};
//auto sortWrapper7_ = [](std::vector<int> vec) {
//    heapSort(vec);
//};
//printTime(s,sortWrapper1_);
//printTime(s,sortWrapper2_);
//printTime(s,sortWrapper3_);
//printTime(s,sortWrapper4_);
//printTime(s,sortWrapper5_);
//printTime(s,sortWrapper6_);
//printTime(s,sortWrapper7_);
//
//
//std::cout<<"                                                      перевернутый";
//std::cout<<'\n';
//generateBackwardOrdered(s);
//auto sortWrapper1_2 = [](std::vector<int> vec) {
//    insertSort(vec);
//};
//auto sortWrapper2_2 = [](std::vector<int> vec) {
//    selectionSort(vec);
//};
//auto sortWrapper3_2 = [](std::vector<int> vec) {
//    bubbleSort1(vec);
//};
//auto sortWrapper4_2 = [](std::vector<int> vec) {
//    bubbleSort2(vec);
//};
//auto sortWrapper5_2 = [](std::vector<int> vec) {
//    chellSort1(vec);
//};
//auto sortWrapper6_2 = [](std::vector<int> vec) {
//    hoarSort(vec, 0, vec.size() - 1);
//};
//auto sortWrapper7_2 = [](std::vector<int> vec) {
//    heapSort(vec);
//};
//printTime(s,sortWrapper1_2);
//printTime(s,sortWrapper2_2);
//printTime(s,sortWrapper3_2);
//printTime(s,sortWrapper4_2);
//printTime(s,sortWrapper5_2);
//printTime(s,sortWrapper6_2);
//printTime(s,sortWrapper7_2);
//
//
///    for(int i = 0; i < s.size(); ++i) {
//        std::cout<<s[i];
//    }

//    try {
//        int age = ReadAge();
//        std::cout << "Возраст корректен: " << age << std::endl;
//    }
//    catch (const WrongAgeException& e) {
//        std::cout << "Ошибка! Некорректный возраст: " << e.age << std::endl;
//        std::cout << "Возраст должен быть от 0 до 127 лет." << std::endl;
//    }
//    catch (...) {
//        std::cout << "Неизвестная ошибка!" << std::endl;
//    }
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
#include "lab4_asd.h"
#include <cstddef>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <iomanip>

int insertSort(std::vector<int>& s) {
    int count = 0;
    for (int i = 1; i < s.size(); ++i) {
        count++;
        int value = s[i];
        int j = i;
        while (j > 0 && s[j - 1] > value) {
            s[j] = s[j - 1];
            --j;
            count++;
        }
        s[j] = value;
    }
    return count;
}
int findMinIndex(std::vector<int> &s,int start,int& count){
    int res = start;
    for (int i = start; i < s.size(); ++i) {
        count++;
        if(s[res] > s[i]){
            res = i;
            count++;
        }
    }
    return res;
}
void swap(int* a,int *b){
    int t = *a;
    *a = *b;
    *b = t;
}

int  selectionSort(std::vector<int> &s){
    int count = 0;
    for (int i = 0; i < s.size(); ++i) {
        count++;
        int res = findMinIndex(s,i,count);
        swap(&s[i],&s[res]);
    }
    return count;
}
int bubbleSort(std::vector<int> &s){
    for (int i = 0; i < s.size()-1; ++i) {
        for (int j = 0; j < s.size() - i -1; ++j) {
            if(s[j] > s[j+1]){
                swap(&s[j],&s[j+1]);
            }
        }
    }

}
int bubbleSort1(std::vector<int> &s){
    int count = 0;
    for (int i = 0; i < s.size()-1; ++i) {
        count++;
        bool flag = true;
        for (int j = 0; j < s.size() - i -1; ++j) {
            count++;
            if(s[j] > s[j+1]){
                count++;
                swap(&s[j],&s[j+1]);
                flag = false;
            }
        }
        if(flag){
            count++;
            break;
        }
    }
    return count;
}
int bubbleSort2(std::vector<int> &s){
    int count = 0;
    int end = s.size()-1;
    while (end > 0){
        count++;
        int lastSwap = 0;
        for (int j = 0; j < end; ++j) {
            count++;
            if(s[j] > s[j+1]){
                lastSwap = j;
                swap(&s[j],&s[j+1]);
                count++;
            }
        }
        end = lastSwap;
    }
    return count;
}
int shellSort(std::vector<int> &s){
    int count = 0;
    int d = s.size()/2;
    while (d > 0) {
        count++;
        for (int i = d; i < s.size(); ++i) {
            count++;
            int value = s[i];
            int j = i;
            while (j >= d && s[j - d] > value) {
                count++;
                s[j] = s[j - d];
                j -= d;
            }
            s[j] = value;
        }
        d /=2;
    }
    return count;
}
int findRightIndex(std::vector<int>& s, int l,int r,int &count){
    int mid = s[(l + r)/2];
    int i = l;
    int j = r;
    while (true){
        count++;
        while (i <= r && s[i] < mid){
            i++;
            count++;
        }
        while (j >= l && s[j] > mid){
            j --;
            count++;
        }
        if(j <= i){
            count++;
            return j;
        }
        swap(&s[i],&s[j]);
        i++;
        j--;
    }
}
int hoarSort(std::vector<int>& s, int l,int r,int &count){

    if(l < r){
        int p = findRightIndex(s,l,r,count);
        hoarSort(s,l,p,count);
        hoarSort(s,p +1,r,count);
    }
    return count;
}
inline int getLeftIndex(int parent_index){
    return parent_index*2 +1;
}
inline int getRightIndex(int parent_index){
    return parent_index*2 + 2;
}
void getTree(std::vector<int>& s,int count){
    int size = s.size();
    while (size > 1){
        count++;
        size/=2;
        for (int i = 0; i < size; ++i) {
            count++;
            int child_left_index = getLeftIndex(i);
            int child_right_index = getRightIndex(i);
            if(child_left_index < s.size() && s[child_left_index] > s[i]){
                count++;
                swap(&s[child_left_index],&s[i]);
            }if(child_right_index < s.size() && s[child_right_index] > s[i]){
                count++;
                swap(&s[child_right_index],&s[i]);
            }
        }
    }
}
int heapSort(std::vector<int>&s){
    int count = 0;
    getTree(s,count);
    int size = s.size();
    while (size >1) {
        count++;
        swap(&s[--size],&s[0]);
        int current_index = 0;
        while (getLeftIndex(current_index) < size){
            count++;
            int max_index = getLeftIndex(current_index);
            if(max_index+1 < size && s[max_index] < s[max_index+1]){
                max_index++;
                count++;
            }
            if(s[current_index] < s[max_index]){
                swap(&s[current_index],&s[max_index]);
                current_index = max_index;
                count++;
            }else{
                count++;
                break;
            }
        }
    }
    return count;
}

void generateRandom(std::vector<std::vector<int>> &s){
    srand(time(0));
    for (auto& i:s) {
        for(auto& j:i){
            j =rand() % 100 + 1;
        }
    }
}
void generateBackwardOrdered(std::vector<std::vector<int>> &s){
    for (auto& i:s) {
        int k = i.size()-1;
        for (auto &j: i) {
            j = k--;
        }
    }
}
void generateOrdered(std::vector<std::vector<int>> &s){
    for (auto& i:s) {
        for (auto &j: i) {
            for (int k = 0; k < i.size(); ++k) {
                j = k;
            }
        }
    }
}

void printCount(std::vector<std::vector<int>> s, std::function<int(std::vector<int>&)> sortFunc){
    std::cout<<'[';
    for(auto vec:s){
        int res = sortFunc(vec);
        std::cout<< res<<", ";
    }
    std::cout<<']';
    std::cout<<'\n';
}
//    std::vector<int> s1(500);
//    std::vector<int> s2(1000);
//    std::vector<int> s3(1500);
//    std::vector<int> s4(2000);
//    std::vector<int> s5(2500);
//    std::vector<int> s6(3000);
//    std::vector<int> s7(3500);
//    std::vector<int> s8(4000);
//    std::vector<int> s9(4500);
//    std::vector<std::vector<int>> s{s1, s2, s3, s4, s5, s6, s7, s8, s9};
//    generateRandom(s);
//    for (int i = 1; i <= 9; ++i) {
//        std::cout << i * 500 << "        |";
//    }
//    std::cout << "                                                      рандомный";
//    std::cout << '\n';
//    auto sortWrapper1 = [](std::vector<int> vec) {
//        return insertSort(vec);
//    };
//    auto sortWrapper2 = [](std::vector<int> vec) {
//        return selectionSort(vec);
//    };
//    auto sortWrapper3 = [](std::vector<int> vec) {
//        return bubbleSort1(vec);
//    };
//    auto sortWrapper4 = [](std::vector<int> vec) {
//        return bubbleSort2(vec);
//    };
//    auto sortWrapper5 = [](std::vector<int> vec) {
//        return shellSort(vec);
//    };
//    auto sortWrapper6 = [](std::vector<int> vec) {
//        int count = 0;
//        return hoarSort(vec, 0, vec.size() - 1, count);
//    };
//    auto sortWrapper7 = [](std::vector<int> vec) {
//        return heapSort(vec);
//    };
//
//    printCount(s, sortWrapper1);
//    printCount(s, sortWrapper2);
//    printCount(s, sortWrapper3);
//    printCount(s, sortWrapper4);
//    printCount(s, sortWrapper5);
//    printCount(s, sortWrapper6);
//    printCount(s, sortWrapper7);
//    generateOrdered(s);
//    std::cout << "                                                      упорядоченный";
//    std::cout << '\n';
//    auto sortWrapper1_ = [](std::vector<int> vec) {
//        return insertSort(vec);
//    };
//    auto sortWrapper2_ = [](std::vector<int> vec) {
//        return selectionSort(vec);
//    };
//    auto sortWrapper3_ = [](std::vector<int> vec) {
//        return bubbleSort1(vec);
//    };
//    auto sortWrapper4_ = [](std::vector<int> vec) {
//        return bubbleSort2(vec);
//    };
//    auto sortWrapper5_ = [](std::vector<int> vec) {
//        return shellSort(vec);
//    };
//    auto sortWrapper6_ = [](std::vector<int> vec) {
//        int count = 0;
//        return hoarSort(vec, 0, vec.size() - 1, count);
//    };
//    auto sortWrapper7_ = [](std::vector<int> vec) {
//        return heapSort(vec);
//    };
//
//    printCount(s, sortWrapper1_);
//    printCount(s, sortWrapper2_);
//    printCount(s, sortWrapper3_);
//    printCount(s, sortWrapper4_);
//    printCount(s, sortWrapper5_);
//    printCount(s, sortWrapper6_);
//    printCount(s, sortWrapper7_);
//    generateBackwardOrdered(s);
//    std::cout << "                                                      упорядоченный перевернутый";
//    std::cout << '\n';
//    auto sortWrapper1_1 = [](std::vector<int> vec) {
//        return insertSort(vec);
//    };
//    auto sortWrapper2_2 = [](std::vector<int> vec) {
//        return selectionSort(vec);
//    };
//    auto sortWrapper3_3 = [](std::vector<int> vec) {
//        return bubbleSort1(vec);
//    };
//    auto sortWrapper4_4 = [](std::vector<int> vec) {
//        return bubbleSort2(vec);
//    };
//    auto sortWrapper5_5 = [](std::vector<int> vec) {
//        return shellSort(vec);
//    };
//    auto sortWrapper6_6 = [](std::vector<int> vec) {
//        int count = 0;
//        return hoarSort(vec, 0, vec.size() - 1, count);
//    };
//    auto sortWrapper7_7 = [](std::vector<int> vec) {
//        return heapSort(vec);
//    };
//
//    printCount(s, sortWrapper1_1);
//    printCount(s, sortWrapper2_2);
//    printCount(s, sortWrapper3_3);
//    printCount(s, sortWrapper4_4);
//    printCount(s, sortWrapper5_5);
//    printCount(s, sortWrapper6_6);
//    printCount(s, sortWrapper7_7);

//#endif //LESSONS_LAB3_ASD_H
