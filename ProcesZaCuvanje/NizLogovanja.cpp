#include "NizLogovanja.h"
#include <stdio.h>
#include <stdlib.h>

bool NizLogovanja_Init(NizLogovanja* n, int pocetniKapacitet)
{
    // TODO: malloc i InitializeCriticalSection
    return false;
}

void NizLogovanja_Unisti(NizLogovanja* n)
{
    // TODO: free i DeleteCriticalSection
}

bool NizLogovanja_Dodaj(NizLogovanja* n, const PodatakLogovanja* p)
{
    // TODO: pod cs; kada je pun, realloc na duplu velicinu (sacuvati stari pokazivac ako ne uspe)
    return false;
}

int NizLogovanja_Broj(NizLogovanja* n)
{
    // TODO: procitati count pod cs
    return 0;
}

void NizLogovanja_Ispisi(NizLogovanja* n)
{
    // TODO: kopirati niz pod cs, pa ispisati van nje
}
