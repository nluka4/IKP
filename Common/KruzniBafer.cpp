#include "KruzniBafer.h"
#include <stdlib.h>
#include <string.h>

bool KruzniBafer_Init(KruzniBafer* b, int pocetniKapacitet)
{
    // TODO: malloc niza, head = tail = count = 0
    return false;
}

void KruzniBafer_Unisti(KruzniBafer* b)
{
    // TODO: free podataka svake preostale poruke, pa free niza
}

bool KruzniBafer_Dodaj(KruzniBafer* b, const Poruka* p)
{
    // TODO: ako je count == kapacitet, prosiriti:
    //       novi niz duple velicine, prepisati elemente redom od head-a, head = 0, tail = count
    //       (sam realloc nije dovoljan kada su podaci prelomljeni preko kraja niza)
    // TODO: kopirati podatke na heap, upisati na tail, pomeriti tail ukrug
    return false;
}

Poruka* KruzniBafer_Pogledaj(KruzniBafer* b, int i)
{
    // TODO: provera granica, zatim &niz[(head + i) % kapacitet]
    return NULL;
}

int KruzniBafer_UkloniDo(KruzniBafer* b, uint32_t potvrdjenId)
{
    // TODO: dok je na head-u msgId <= potvrdjenId: free podataka, pomeriti head, smanjiti count
    return 0;
}
