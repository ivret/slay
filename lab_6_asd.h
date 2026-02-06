
#ifndef LESSONS_LAB_6_ASD_H
#define LESSONS_LAB_6_ASD_H
#include "iostream"
#include <windows.h>
#include <exception>
#include "stack_my.h"
#include "queue.h"
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <map>
//#include "tree_lab7.h"
typedef struct TInquiry
{
    char Name[10]; // имя запроса
    unsigned Time; // время обслуживания
    char T; // тип задачи 1 — Т1, 2 — Т2
};
void initTInquiry(TInquiry *ti,std::string s,int t,char type){
    ti->Time = t;
    for (int i = 0; i < 10; ++i) {
        ti->Name[i] = s[i];
    }
    ti->T = type;
}
void printTI(TInquiry s){
    std::cout<<s.Time<<' '<<s.T<<' '<<s.Name;
    std::cout<<std::endl;
}
void printStack(Stack* st){
    BeginPtr(st);
    for (int i = 0; i < st->N; ++i) {
        TInquiry cur;
        ReadList(st,(baseType* )&cur);
        printTI(cur);
        MovePtr(st);
    }
}
void printFifo(Fifo* f){
    for (int i = f->uk1; i != f->uk2; i = (i +1)%f->sizeBuf) {
        printTI(*(TInquiry*)(f->Buf[i]));
    }
}
void res_6(){
    TInquiry e1;
    TInquiry e2;
    TInquiry e3;
    TInquiry e4;
    TInquiry e5;
    TInquiry e6;
    TInquiry e7;
    TInquiry e8;
    TInquiry e9;
    TInquiry e10;
    initTInquiry(&e1,"request1",100,'1');
    initTInquiry(&e2,"request2",100,'2');
    initTInquiry(&e3,"request3",100,'1');
    initTInquiry(&e4,"request4",100,'2');
    initTInquiry(&e5,"request5",6,'1');
    initTInquiry(&e6,"request6",100,'1');
    initTInquiry(&e7,"request7",6,'1');
    initTInquiry(&e8,"request8",45,'2');
    initTInquiry(&e9,"request9",6,'1');
    initTInquiry(&e10,"request10",8,'1');
    std::vector<std::pair<int, TInquiry>> tasks = {{3,e1},{5,e2},{10,e3},
                                                   {10,e4},{10,e5},{12,e6}};
    Fifo f1;
    InitFifo(&f1,sizeof (TInquiry),100);
    Fifo f2;
    InitFifo(&f2,sizeof (TInquiry),100);
    Stack stack;
    InitStack(&stack, 100);
    TInquiry p1;
    initTInquiry(&p1,"noTask",0,'1');
    TInquiry p2;
    initTInquiry(&p2,"noTask",0,'1');
    int current_t = 1;
    int current_task_index  = 0;
    while(current_task_index < tasks.size() || !EmptyFifo(&f1) || !EmptyFifo(&f2)||
          !EmptyStack(stack) || p1.Time > 0 || p2.Time > 0){
        while(current_task_index < tasks.size() && current_t == tasks[current_task_index].first){
            if(tasks[current_task_index].second.T == '1'){
                PutFifo(&f1,&tasks[current_task_index].second);
            }else{
                PutFifo(&f2,&tasks[current_task_index].second);
            }
            ++current_task_index;
        }
        if (!EmptyFifo(&f1)&& p1.Time == 0) {
            GetFifo(&f1, &p1);
        }
        if ((p1.T == '2' && p1.Time > 0) && p2.Time == 0) {
            p2 = p1;
            GetFifo(&f1, &p1);
        }
        if (p2.Time > 0 && (p1.T == '2' && p1.Time > 0)&& !EmptyFifo(&f1)){
            PutStack(&stack, &p1);
            GetFifo(&f1,&p1);
        }
        if (!EmptyFifo(&f2) && p2.Time == 0) {
            GetFifo(&f2, &p2);
        }
        if (!EmptyFifo(&f2) && p2.Time > 0 && p1.Time == 0 && EmptyFifo(&f1)) {
            GetFifo(&f2, &p1);
        }
        if (!EmptyStack(stack)) {
            if (EmptyFifo(&f2) && p2.Time == 0) {
                GetStack(&stack, (baseType *) &p2);
            }
            if (EmptyFifo(&f1) && p1.Time == 0) {
                GetStack(&stack, (baseType *) &p1);
            }
        }
        if(p1.Time > 0){
            p1.Time--;
        }
        if(p2.Time > 0){
            p2.Time--;
        }
        std::cout<<current_t<<std::endl;
        std::cout<<"вывод очереди1"<<std::endl;
        printFifo(&f1);
        std::cout<<"вывод очереди2"<<std::endl;
        printFifo(&f2);
        std::cout<<"вывод стека"<<std::endl;
        printStack(&stack);
        std::cout<<"процессор 1"<<std::endl;
        if(std::string(p1.Name) != "noTask"){
            printTI(p1);
        }
        std::cout<<"процессор 2"<<std::endl;
        if(std::string(p2.Name) != "noTask"){
            printTI(p2);
        }
        ++current_t;
    }
}
#endif //LESSONS_LAB_6_ASD_H
