#include "iostream"
#include "cmath"

#ifndef LESSONS_LAB6_H
#define LESSONS_LAB6_H
int abs(int x){
    return (x < 0 ? -x:x);
}
int max2(int a,int b){
    return (a < b?b:a);
}
int max3(int a,int b,int c){
    return max2(a, max2(c,b));
}
double getDistance(int x1,int y1,int x2,int y2){
    int x3 = x1-x2;
    int y3 = y1 - y2;
    return sqrt(pow(x3,2) + pow(y3,2));
}
void solveX2(int a,int b,int c){
    double D = b*b - 4*a*c;
    if(D < 0){
        std::cout<<"нет решений";
    }else if(D == 0){
        std::cout<<-b/2*a;
    }else{
        std::cout<<(-b+ sqrt(D))/(2*a)<<std::endl;
        std::cout<<(-b-sqrt(D))/(2*a);
    }
}
bool isDigit(char x){
    return x >= '0' && x <= '9';
}

void swap(float* x,float* y){
    float t = *x;
    *x = *y;
    *y = t;
}
void sort2(float *x,float *y){
    if(*x > *y){
        swap(x,y);
    }
}

void sort3Float(float *x, float *y, float *z){
    sort2(x, y);
    sort2(y,z);
    sort2(x,y);
}
void swapInt(int* x,int* y){
    int t = *x;
    *x = *y;
    *y = t;
}
void sort2Int(int *x,int *y){
    if(*x > *y){
        swapInt(x,y);
    }
}
void sort3Int(int *x, int *y, int *z){
    sort2Int(x, y);
    sort2Int(y,z);
    sort2Int(x,y);
}
bool isTrianglePossible(int a, int b, int c){
    sort3Int(&a,&b,&c);
    return a + b > c;
}

bool isRectangular(int a,int b,int c){
    int x = a,y = b,z = c;
    sort3Int(&x,&y,&z);
    return x*x + y*y  == c*c;
}
bool isSharpAngledTriangle(int a,int b,int c){
    int x = a,y = b,z = c;
    sort3Int(&x,&y,&z);
    return x*x + y*y  > c*c;
}
bool isBluntAngledTriangle(int a,int b,int c){
        int x = a,y = b,z = c;
        sort3Int(&x,&y,&z);
        return x*x + y*y  < c*c;
}
void getTriangleTypeLength(int a,int b, int c){
        if(!isTrianglePossible(a,b,c)){
            std::cout<<-1;
        }else{
            if(isRectangular(a,b,c)){
                std::cout<<1;
            }else if(isBluntAngledTriangle(a,b,c)){
                std::cout<<2;
            }else if(isSharpAngledTriangle(a,b,c)){
                std::cout<<0;
            }
        }
}

bool isPrime(int n){
    bool prime = false;
    for (int i = 1; i < n; ++i) {
        if(n % i == 0){
            prime = true;
        }
    }
    return prime;
}
bool isPrime1(int n){
    int t = (static_cast<int>(sqrt(n))) +1;
    bool prime = false;
    std::cout<<t;
    for (int i = 2; i <= t; ++i) {
        if(n % i == 0){
            prime = true;
            break;
        }
    }
    return prime;
}

bool isPrime2(int n){
    int t = (static_cast<int>(sqrt(n))) +1;
    bool prime = true;
    if(n % 2 == 0){
        prime = false;
        return prime;
    }
    for (int i = 3; i <= t; i+=2) {
        if(n % i == 0){
            prime = false;
            break;
        }
    }
    return prime;
}
bool isPerfectDigit(int x){
    if(x == 1){
        return false;
    }
    int divisors_sum = 1;
    int x_sqrt = static_cast<int>(sqrt(x)) + 1;
    for (int i = 2; i < x_sqrt; ++i) {
        if(x % i == 0){
            int second_multiplier = x / i;
            divisors_sum += i;
            if(i != second_multiplier) {
                divisors_sum += second_multiplier;
            }
        }
    }
    return divisors_sum == x;
}
void printPerfectDigits(int n){
    for (int i = 1; i < n; ++i) {
        if(isPerfectDigit(i)){
            std::cout<<i<<" ";
        }
    }
}
bool isPalindrome(int n){
    std::string ls = std::to_string(n);
    int i = 0;
    int j = static_cast<int>(ls.size()) - 1;
    while (i < j){
        if(ls[i++] != ls[j--]) {
            return false;
        }
    }
    return true;
}
void printPalindrome(int n){
    for (int i = 0; i < n; ++i) {
        if(isPalindrome(i)){
            std::cout<<i<<"  ";
        }
    }
}
bool isHappy(int n){
    int n1 = n/1000;
    int res = 0;
    int res2 = 0;
    for (int i = 0; i < 3; ++i) {
        res += n % 10;
        n /=10;
        res2 += n1%10;
        n1 /=10;
    }
    return res2 == res;
}

































#endif //LESSONS_LAB6_H
