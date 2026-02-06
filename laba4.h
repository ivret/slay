#include <array>
#include <vector>
#include <unordered_set>
#include "iostream"

#ifndef TASK_LABA4_H
#define TASK_LABA4_H
void task6(){
    int n;
    std::cin>>n;
    int x;
    std::cin>>x;
    int max_element = x;
    int min_element = x;
    while (--n){
        int current;
        std::cin>>current;
        if(current > max_element){
            max_element = current;
        }else if(current < min_element){
            min_element = current;
        }
    }
    std::cout<<max_element - min_element;
}
void task7(){
    int x;
    std::cin>>x;
    int evenSum = 0;
    while(x){
        if(x%2 == 0){
            evenSum += x;
        }
        std::cin>>x;
    }
    std::cout<<evenSum;
}
void task8(){
    int x;
    std::cin>>x;
    int max_digit = 0;
    while (x){
        if(int r = x%10; r > max_digit){
            max_digit = r;
        }
        x /= 10;

    }
    std::cout<<max_digit;
}

void task9(){
    int x;
    std::cin>>x;
    int odd_amount = 0;
    int even_amount =  0;
    while (x){
        if(x % 2){
            odd_amount++;
        }else{
            even_amount++;
        }
        std::cin>>x;
    }
    std::cout<<odd_amount<<" "<<even_amount;
}
void task10(){
    int x;
    std::cin>>x;
    int res = 1;
    while (x){
        if(int r = x%10;r) {
            res *= r;

        }
        x /= 10;
    }
    std::cout<<res;
}
void task11(){
    int n;
    int digit;
    int amount_digit = 0;
    int k;
    std::cin>>n>>digit>>k;
    while (n){
        if(int r = n%10;digit == r){
            amount_digit ++;
        }
        n /=10;
    }
    if(amount_digit == k){
        std::cout<<"Yes";
    }else{
        std::cout<<"No";
    }

}
void task12(){
    int x;
    std::cin>>x;
    int min_element = x;
    int after_last_min ;
    bool is_after_last_min = true;
    while (x){
        if(x <= min_element){
            min_element = x;
            is_after_last_min = true;
        }else if(is_after_last_min){
            after_last_min = x;
            is_after_last_min = false;
        }
        std::cin>>x;

    }
    if(is_after_last_min){
        std::cout<<"Not found";
    }else{
        std::cout<<after_last_min;
    }

}
void task13(){
    int x;
    std::cin>>x;
    int max_first_element = x;
    int preceding_max_element = x;
    int preceding_element = INT_MIN;
    bool is_previous_value = false;
    while (x){
        if(x > max_first_element){
            max_first_element = x;
            preceding_max_element = preceding_element;
            is_previous_value = true;
        }
        preceding_element = x;
        std::cin>>x;
    }
    if(is_previous_value){
        std::cout<<preceding_max_element;
    }else{
        std::cout<<"No";
    }

}
void task14(){
    char ch ;
    int letters_amount = 0;
    while (std::cin.get(ch) && ch != '\n'){
        if((ch > 'a' && ch < 'z') || (ch > 'A' && ch < 'Z')){
            letters_amount ++;
        }

    }
    std::cout<<letters_amount;
}
std::array<bool,256> generateIsVowelArray(){
    std::array<bool, 256> is_vowel_array {};
    std::string vowels = "qwrtpsdfghjklzxcvbnm";
    for(auto ch:vowels){
        is_vowel_array[static_cast<unsigned char>(ch)] = true;
    }
    return is_vowel_array;
}
bool isAlphaVowel(char ch){
    const static std::unordered_set<char> is_vowel = {
            'q','w','r','t','p','s','d','f','g',
            'h','j','k','l','z','x','c','v','b',
            'n','m'
    };
    return is_vowel.contains(ch);
}
void task15(){
    char ch;
    int vowels_amount = 0;
    while (std::cin.get(ch) && ch != '\n'){
        if(isAlphaVowel(ch)){
            vowels_amount++;
        }
    }
    std::cout<<vowels_amount;
}
void task16(){
    int x;
    std::cin>>x;
    if(x == 0){
        return;
    }
    int digit;
    std::cin>>digit;
    int previous = x;
    int ascending_amount = 0;
    int descending_amount = 0;
    int equal_amount = 0;
    int amount_digit = 0;
    while (digit){
        if(digit > previous){
            ascending_amount++;
        }else if(digit < previous){
            descending_amount++;
        }else if(digit == previous){
            equal_amount++;
        }
        previous = digit;
        amount_digit ++;
        std::cin>>digit;
    }
    if(amount_digit == 0){
        std::cout<<"No";
        return;
    }

    if(amount_digit == ascending_amount){
        std::cout<<"упородоченный по возрастанию";
    }else if(amount_digit == descending_amount){
        std::cout<<"упорядоченный по убыванию";
    }else if(amount_digit == equal_amount){
        std::cout<<"все равно";
    }else{
        std::cout<<"перемешан";
    }


}
void task16_1(){
    int x;
    std::cin>>x;
    if(x == 0){
        return;
    }
    int digit;
    std::cin>>digit;
    int previous = x;
    bool is_descending = true;
    bool  is_ascending = true;
    while (digit){
        if(digit > previous){
            is_descending = false;
        }else if(digit < previous){
            is_ascending = false;
        }
        previous = digit;
        std::cin>>digit;
    }
    if(is_ascending && is_descending){
        std::cout<<"равно";
    }else if(!is_descending && is_ascending){
        std::cout<<"по возрастанию";
    }else if(!is_ascending && is_descending){
        std::cout<<"по убыванию";
    }else{
        std::cout<<"No";
    }
}
void task17(){
    char x;
    int sum_res = 0;
    while (std::cin.get(x) && x != '.'){
        if(x > '0' && x <='9'){
            sum_res += atoi(&x);
        }
    }
    std::cout<<sum_res;
}

#endif //TASK_LABA4_H
