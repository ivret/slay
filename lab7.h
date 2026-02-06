

#ifndef LESSONS_LAB7_H
#define LESSONS_LAB7_H
#include "iostream"
#include "cmath"

int printOct(unsigned long long x){
    if(x == 0){
        std::cout<<'0';
    }
    std::vector<char> oct;
    while (x != 0){
        char digit = static_cast<char>(x&7);
        oct.push_back(digit);
        x>>=3;
    }
    while (!oct.empty()){
        putchar('0' + oct.back());
        oct.pop_back();
    }
}


int factory(int n){
    if(n == 0){
        return 1;
    }
    return n*factory(n-1);
}

int printOctRec(unsigned long long x) {
    if (x < 8) {
        return putchar(static_cast<char>(x) + '0');
    }

    char digit = static_cast<char>(x & 7);
    printOctRec(x >> 3);
    return putchar(digit + '0');
}


unsigned long long deleteOctNumber(unsigned long long x, int digit){
    unsigned long long res = 0;
    int k = 0;
    while (x){
        unsigned long long remain = x&7;
        if(remain != digit){
            res |= remain<<k;
            k+=3;
        }
        x = x>>3;
    }
    return res;
}
void swapPairBites(int x){
    int res = 0;
    int k = 0;
    while (x > 1){
        int a = (x % 2);
        x /= 2;
        int b = (x % 2);
        res += b << k;
        k += 1;
        res += a << k;
        k++;
        x /= 2;
    }
    if(x == 1){
        res+=1<<k;
    }
    std::cout<<res;
}
int swapPairBites1(int x){
    int res = 0;
    int k = 0;
    while (x > 1){
        res |= (((x & 1) << 1) | ((x & 2) >> 1)) << k;
        x >>= 2;
        k += 2;
    }
    if (x == 1) {
        res |= 1 << k;
    }
    return res;
}
void invertHex(int x){
    int k = 0;
    int res = 0;
    std::vector<int> r;
    while (x){
        r.push_back(x&15);
        k+=4;
        x>>=4;
    }
    for(int i = 0; i < r.size(); ++i) {
        k-=4;
        res |= r[i]<<k;
        x>>=4;
    }
    std::cout<<res;
}

void invertHex1(int x){
    int res = 0;
    while (x){
        res = (res << 4);
        res += (x%16);
        x/=16;
    }
    std::cout<<res;
}
bool isPol(int x){
    std::string res = std::to_string(x);
    int j = res.size()-1;
    int i = 0;
    while (i <= j){
        if(res[i++] != res[j--]){
            return false;
        }
    }
    return true;
}
int translateTenInBin(int x){
    int res = 0;
    int k = 1;
    while (x){
        res += (x%2)*k;
        k*=10;
        x/=2;
    }
    return res;
}
bool isBinPoly(int x){
    int pol = translateTenInBin(x);
    if(isPol(pol)){
        return true;
    }else{
        return false;
    }
}

int mixing2numbers(int digit1,int digit2){
    int res = 0;
    int k = 0;
    while (digit1 > 0 || digit2 > 0){
        res |= (digit2&1)<<k;
        digit2>>=1;
        k|=1;
        k+=1;
        res |=(digit1&1)<<k;
        digit1>>=1;
        k|=1;
    }
    return res;
}

void maxInitAmount(int x){
    int init_amount = 0;
    int current = 0;
    while (x){
        if(x&1){
            current++;
        }else{
            if(init_amount < current){
                init_amount = current;
            }
            current = 0;
        }
        x>>=1;
    }
    if(current > init_amount){
        std::cout<<current;
    }else{
        std::cout<<init_amount;
    }
}
void res1(int x,int k){
    std::string res = std::to_string(translateTenInBin(x));
    std::string amount = "";
    for (int i = 0; i < k; ++i) {
        amount += res[i];
    }
    std::string t = "";
    for (int i = k; i < res.size(); ++i) {
        t +=res[i];
    }
    int it = std::stoi(t +amount  );
    int l = 1;
    int sum = 0;
    while (it){
        sum += (it&1)*l;
        l*=2;
        it/=10;
    }
    std::cout<<sum;
}

void printBin(unsigned long long x){
    if(x == 0){
        std::cout<<'0';
    }
    std::vector<char> oct;
    while (x != 0){
        char digit = static_cast<char>(x&1);
        oct.push_back(digit);
        x>>=1;
    }
    while (!oct.empty()){
        putchar('0' + oct.back());
        oct.pop_back();
    }
}
int deleteEvenNumber(int x){
    int t = 0;
    int zero_sum = 0;
    int digit_sum = 0;
    while(x){

        t <<= 1;
        t |= x & 1;
        x >>= 1;
        if(t == 0){
            zero_sum++;
        }
        if(t > 0){
            digit_sum++;
        }
    }
    while(t){
        x <<= 1;
        x |= t & 1;
        t >>= 2;
    }
    if(digit_sum & 1){
        zero_sum--;
    }
    while (zero_sum){
        x <<=1;
        x += 0;
        zero_sum>>=2;

    }
    return x;
}

int swapByte(int x){
    int cof = 0;
    int res = 0;
    int t = 7;
    while (x){
        res |= (x&1)<<(t+cof);
        t--;
        if(t == -1){
            t = 7;
            cof+=8;
        }
        x>>=1;
    }
    return res;
}
int package(int x){
    int cof = 1;
    int res = 0;
    while (cof <= x){
        cof<<=1;
        res++;
    }
    return res;
}




















#endif //LESSONS_LAB7_H
