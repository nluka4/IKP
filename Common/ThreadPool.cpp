#include "ThreadPool.h"
#include <stdlib.h>

static DWORD WINAPI NitRadnik(LPVOID param)
{
    // TODO: dok radi: cekati semPosao, skinuti posao pod cs, izaci iz cs, pa izvrsiti posao
    return 0;
}

bool ThreadPool_Init(ThreadPool* p, int brojNiti)
{
    // TODO: cs, semafor sa pocetnom vrednoscu 0, pa CreateThread(NitRadnik) brojNiti puta
    return false;
}

bool ThreadPool_Dodaj(ThreadPool* p, FunkcijaPosla funkcija, void* argument)
{
    // TODO: posao na kraj liste pod cs, pa ReleaseSemaphore
    return false;
}

void ThreadPool_Ugasi(ThreadPool* p)
{
    // TODO: InterlockedExchange(&radi, 0), ReleaseSemaphore za svaku nit, cekati niti,
    //       CloseHandle, osloboditi preostale poslove, DeleteCriticalSection
    // Paznja: WaitForMultipleObjects prima najvise 64 handle-a.
}
