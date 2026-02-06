
#ifndef LESSONS_TRIAL_PERIOD_H
#define LESSONS_TRIAL_PERIOD_H
#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <math.h>
#include <algorithm>
#include <string>

void print_map(){
    std::map<std::string,int> years = {
            {"Moscow",1147},
            {"rome",-778},
            {"London",78}
    };
    for (auto & [name,year]:years) {
        std::cout<<name<< ':'<<year<<std::endl;
    }
}
void unique_words_sum(){
    std::map<std::string,int> freqs;
    std::string word;
    while (std::cin>>word){
        ++freqs[word];
    }
    for(auto &[word1,freq]:freqs){
        std::cout<<word1<<':'<<freq;
    }
}
void sort_words_amount(){
    std::unordered_map<std::string, int> data;
    std::string word;
    while (std::cin>>word){
        if(word == "red"){
            break;
        }
        ++data[word];
    }
    std::vector<std::pair<std::string,int>> sorted_by_data(data.begin(),data.end());

    std::sort(sorted_by_data.begin(),sorted_by_data.end(),[](const auto&p1,const auto &p2){
        return std::tie(p1.second,p1.first) > std::tie(p2.second,p2.first);
    });
    for(auto&[word1,freq]:sorted_by_data){
        std::cout<<word1<<':'<<freq;
    }
}
void printTheOccurrence(){
    std::set<int> freqs;
    int x;
    while (std::cin>>x){
        if(freqs.find(x)!= freqs.end()){
            std::cout<<"NO"<<std::endl;
        }else{
            std::cout<<"YES"<<std::endl;
        }
        freqs.insert(x);
    }
}
//void print_unique(){
//    std::map<char,int> freqs;
//    std::string word;
//    std::cin>>word;
//    while (!word.empty()){
//        ++freqs[word.back()];
//        word.pop_back();
//    }
//    while (std::cin>>word){
//        for (int i = 0; i < word.length(); ++i) {
//            if(auto iter = freqs.find(word[i]); iter != freqs.end()){
//                freqs[word[i]] = 0;
//            }
//        }
//    }
//    for(auto & [res,red]: freqs){
//        if(red != 0){
//            std::cout<<res;
//        }
//    }
//}
void print_unique(){
    std::map<char,int> freqs;
    int sum_words = 0;
    std::string word;
    while (std::cin>>word){
        sum_words++;
        std::set<char> unique;
        for (size_t i = 0; i < word.length(); ++i) {
            if(!unique.contains(word[i])){
                unique.insert(word[i]);
                ++freqs[word[i]];
            }
        }
    }
    for(auto& [symbol,digit]:freqs){
        if(digit == sum_words){
            std::cout<<symbol;
        }
    }
}
void print(){

    std::string input;
    std::set<std::string> ways;
    while (getline(std::cin,input)){
        for (size_t i = 1; i < input.length(); ++i) {
            if(input[i] == '/'){
                std::string sub = input.substr(0,i+1);
                ways.insert(sub);
            }
        }
    }
    std::cout<<'/'<<std::endl;
    for(auto& way:ways){
        std::cout<<way<<std::endl;
    }
}
void print1(){
    int n;
    std::cin>>n;
    std::unordered_map<int,std::set<std::string>> notes;
    for (int i = 0; i < n; ++i) {
        std::string word;
        int page;
        std::cin>>word>>page;
        notes[page].insert(word) ;
    }
    for(auto& [page,words]:notes){
        std::cout<<page;
        for(auto& word:words){
            std::cout<<' '<<word;
        }
        std::cout<<std::endl;
    }

}
void print2(){
    int m,n;
    std::cin>>m>>n;
    std::map<std::string,int> gram;
    for (int i = 0; i < m; ++i) {
        std::string t;
        std::cin>>t;
        int size_t_w = t.length();
        if(size_t_w > n){
            for (int j = n; j < size_t_w; ++j) {
                int k = 0;
                std::string sub_str = t.substr(k,j);
                k++;
                ++gram[sub_str];
            }
        }else{
            ++gram[t];
        }
    }
    std::vector<std::pair<std::string,int>> sortedGram(
            gram.begin(),
            gram.end());
    std::sort(sortedGram.begin(),
              sortedGram.end(),
              [](const auto&p1,const auto&p2){
                  return std::tie(p2.second,p1.first) < std::tie(p1.second,p2.first);
              });
    for(auto&[word, frequency]:sortedGram){
        std::cout<<word<<" - "<<frequency<<std::endl;
    }


}
void print3(){
    std::string input;
    getline(std::cin,input);
    std::map<std::string,int> frequency;
    int j = 0;
    std::string word;
    for (char c:input) {
        if(isalpha(c)){
            word += c;
        }else if(!word.empty()){
            ++frequency[word];
            word.clear();
        }
    }
    if(!word.empty()){
        ++frequency[word];
    }
    std::vector<std::pair<std::string,int>> freq(
            frequency.begin(),
            frequency.end());
    std::sort(freq.begin(),freq.end(),[](const auto& p1,const auto& p2){
        return std::tie(p2.second,p2.first) < std::tie(p1.second,p1.first);
    });
    int max_word = 0;
    for(auto& [word1,freq1]:freq){
        if(freq1 > max_word){
            max_word = freq1;
        }
    }
    for(auto& [word1,freq1]:freq){
        if(freq1 == max_word){
            std::cout<<word1<<" - "<<freq1<<std::endl;
        }
    }
}
bool print4(std::vector<int>& num){
    std::unordered_set<int> set_el;
    for(int i : num) {
        if(set_el.contains(i)){
            return false;
        }else{
            set_el.insert(i);
        }
    }
    return true;
}
#endif //LESSONS_TRIAL_PERIOD_H
