#pragma once
#include "ReplikacijaApi.h"
#include "NizLogovanja.h"

typedef struct {
    char          queueName[MAX_IME_REDA];
    const char*   portKlijenata;
    NizLogovanja  logovanja;
    volatile LONG radi;
} ProcesZaCuvanje;

DWORD WINAPI NitTK(LPVOID proces);      // klijenti, select()
DWORD WINAPI NitTRP(LPVOID proces);     // isporuke od replikatora
