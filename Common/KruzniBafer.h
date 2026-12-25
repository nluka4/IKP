#pragma once
// Prosirivi kruzni bafer poruka (vezbe 1).
// NIJE thread-safe: ko ga koristi, stiti ga svojom kriticnom sekcijom.
#include "Protokol.h"

typedef struct {
    uint32_t msgId;
    uint8_t  tip;                       // REP_CREATE_QUEUE ili REP_DATA
    char     queueName[MAX_IME_REDA];
    int      velicina;
    char*    podaci;                    // kopija na heap-u, vlasnik je bafer
} Poruka;

typedef struct {
    Poruka* niz;
    int     kapacitet;
    int     head;                       // najstarija poruka
    int     tail;                       // mesto sledeceg upisa
    int     count;
} KruzniBafer;

bool KruzniBafer_Init(KruzniBafer* b, int pocetniKapacitet);
void KruzniBafer_Unisti(KruzniBafer* b);

// Kopira poruku na kraj. Kada je bafer pun, prvo udvostruci kapacitet.
bool KruzniBafer_Dodaj(KruzniBafer* b, const Poruka* p);

// Vraca i-tu poruku od pocetka bez uklanjanja, ili NULL.
// Pokazivac vazi samo dok se drzi kriticna sekcija bafera.
Poruka* KruzniBafer_Pogledaj(KruzniBafer* b, int i);

// Uklanja sa pocetka sve poruke ciji je msgId <= potvrdjenId. Vraca broj uklonjenih.
int KruzniBafer_UkloniDo(KruzniBafer* b, uint32_t potvrdjenId);
