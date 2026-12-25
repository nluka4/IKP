#pragma once
// Hash mapa sa ulancavanjem, kljuc je string (vezbe 1).
// NIJE thread-safe: ko je koristi, stiti je svojom kriticnom sekcijom.
#include "Protokol.h"

typedef struct CvorMape {
    char             kljuc[MAX_IME_REDA];
    void*            vrednost;
    struct CvorMape* next;
} CvorMape;

typedef struct {
    CvorMape** tabela;
    int        velicina;
    int        count;
} HashMapa;

typedef void (*FunkcijaZaVrednost)(void* vrednost);

bool HashMapa_Init(HashMapa* m, int velicina);

// Za svaku vrednost poziva oslobodi (ako nije NULL), pa oslobadja cvorove i tabelu.
void HashMapa_Unisti(HashMapa* m, FunkcijaZaVrednost oslobodi);

// Vraca vrednost ili NULL ako kljuc ne postoji.
void* HashMapa_Nadji(HashMapa* m, const char* kljuc);

// Vraca false ako kljuc vec postoji ili nema memorije.
bool HashMapa_Dodaj(HashMapa* m, const char* kljuc, void* vrednost);
