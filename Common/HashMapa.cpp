#include "HashMapa.h"
#include <stdlib.h>
#include <string.h>

bool HashMapa_Init(HashMapa* m, int velicina)
{
    // TODO: calloc tabele pokazivaca
    return false;
}

void HashMapa_Unisti(HashMapa* m, FunkcijaZaVrednost oslobodi)
{
    // TODO: proci sve liste, osloboditi vrednosti i cvorove, pa tabelu
}

void* HashMapa_Nadji(HashMapa* m, const char* kljuc)
{
    // TODO: indeks = hash(kljuc) % velicina, pa strcmp kroz listu
    return NULL;
}

bool HashMapa_Dodaj(HashMapa* m, const char* kljuc, void* vrednost)
{
    // TODO: hash funkcija (npr. djb2), novi cvor na pocetak liste
    return false;
}
