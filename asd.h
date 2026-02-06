
#ifndef LESSONS_ASD_H
#define LESSONS_ASD_H

#include <algorithm>
#include <string>
#include <iostream>

void BinaryStringToBitArray(std::string& s, unsigned char* a, int size) {
    for (int i = 0; i < size; ++i) {
        a[i] = 0;
        for (int j = 0; j < 8; ++j) {
            a[i] |= (s[i*8 + j] - '0') << (7 - j); // старший бит слева
        }
    }
}

void res(std::string& s, void* value) {
    unsigned char a[s.size() / 8];
    BinaryStringToBitArray(s, a, s.size() / 8);
    std::reverse(a,a+(s.size() / 8));
    memcpy(value, a, s.size() / 8);
}

struct WrongAgeException {
    int age;
};

int ReadAge() {
    int age;
    std::cin >> age;
    if (age < 0 || age >= 128) {
        throw WrongAgeException(age);
    }
    return age;
}
void Copies(char* dest, const char* src, int n,int size){
    for (int i = 0; i < n; ++i) {
        memcpy(dest + (i*size),src,size);
    }
    dest[n*size] = '\n';
}

//std::string s = "00000000000000000000000000000011";
//int b;
//res(s,&b);
//std::cout<<b;
#endif //LESSONS_ASD_H
