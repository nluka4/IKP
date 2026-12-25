#pragma once
// Dinamicki niz logovanja koji dele niti TK i TRP; sam stiti svoje podatke.
#include "../Common/Mreza.h"

typedef struct {
    PodatakLogovanja* niz;          // vreme je ovde u host redosledu bajtova
    int               count;
    int               kapacitet;
    CRITICAL_SECTION  cs;
} NizLogovanja;

bool NizLogovanja_Init(NizLogovanja* n, int pocetniKapacitet);
void NizLogovanja_Unisti(NizLogovanja* n);
bool NizLogovanja_Dodaj(NizLogovanja* n, const PodatakLogovanja* p);
int  NizLogovanja_Broj(NizLogovanja* n);
void NizLogovanja_Ispisi(NizLogovanja* n);
