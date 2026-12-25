#pragma once
// Fiksan broj niti radnika + red poslova + semafor (vezbe 2).
#include <winsock2.h>   // pre windows.h
#include <windows.h>

typedef void (*FunkcijaPosla)(void* argument);

typedef struct Posao {
    FunkcijaPosla funkcija;
    void*         argument;
    struct Posao* next;
} Posao;

typedef struct {
    HANDLE*          niti;
    int              brojNiti;
    Posao*           head;          // red poslova: FIFO lista sa head i tail
    Posao*           tail;
    CRITICAL_SECTION cs;            // stiti red poslova
    HANDLE           semPosao;      // broj poslova koji cekaju
    volatile LONG    radi;          // 0 = gasenje
} ThreadPool;

bool ThreadPool_Init(ThreadPool* p, int brojNiti);
bool ThreadPool_Dodaj(ThreadPool* p, FunkcijaPosla funkcija, void* argument);

// Uredno gasenje: zastavica, budjenje svih niti, cekanje, oslobadjanje.
void ThreadPool_Ugasi(ThreadPool* p);
