
#ifndef LESSONS_QUEUE_H
#define LESSONS_QUEUE_H

#include <cstring>
#include <memory>

const int FifoOk = 0;
const int FifoUnder = 1;
const int FifoOver = 2;
int FifoError; // Переменная ошибок
typedef void *baseType;
typedef struct Fifo{
    baseType *Buf;
    unsigned sizeBuf; // Максимальная длина очереди
    unsigned sizeEl; // Размер элемента очереди
    unsigned uk1; // Указатель на «голову» очереди
    unsigned uk2; // Указатель на «хвост» очереди
    unsigned N;   // Количество элементов очереди
};
// Инициализация очереди
void InitFifo(Fifo* f, unsigned sizeEl, unsigned sizeBuf){
    f->N = 0;
    f->sizeBuf = sizeBuf;
    f->sizeEl = sizeEl;
    f->uk1 = 0;
    f->uk2 = 0;
    f->Buf = new baseType[sizeBuf];
    for (int i = 0; i < sizeBuf; ++i) {
        f->Buf[i]  = new char[sizeEl];
    }
}
/* Поместить элемент в очередь */
void PutFifo(Fifo *f, void *E){
    if(!f || !E){
        FifoError = FifoOver;
        return;
    }
    if(f->N +1 >= f->sizeBuf ){
        FifoError = FifoOver;
        return;
    }
    memcpy(f->Buf[f->uk2],E,f->sizeEl);
    f->uk2 = (f->uk2 +1)%f->sizeBuf;
    f->N++;
    FifoError = FifoOk;
}
// Извлечь элемент из очереди
void GetFifo(Fifo *f, void *E){
    if(!f || !E){
        FifoError = FifoOver;
        return;
    }
    if(f->N == 0){
        FifoError = FifoUnder;
        return;
    }

    memcpy(E,f->Buf[f->uk1],f->sizeEl);
    f->uk1 = (f->uk1 +1)%f->sizeBuf;
    f->N--;
    FifoError = FifoOk;
}
// Прочитать элемент
void ReadFifo(Fifo *f, void *E){
    if(!f || !E){
        FifoError = FifoOver;
        return;
    }
    if(f->N == 0){
        FifoError = FifoUnder;
        return;
    }
    memcpy(E,f->Buf[f->uk1],f->sizeEl);
    FifoError = FifoOk;
}
// Проверка, пуста ли очередь?
int  EmptyFifo(Fifo *f){
    if(!f){
        FifoError = FifoOver;
        return 0;
    }
    return (f->N == 0);
}
// Разрушить очередь
void DoneFifo(Fifo *f){
    if(!f){
        FifoError = FifoOver;
        return ;
    }
    for (int i = 0; i < f->N; ++i) {
        delete[] (char*)f->Buf[i];
    }
    delete[] f;
    FifoError = FifoOk;

}

#endif //LESSONS_QUEUE_H
