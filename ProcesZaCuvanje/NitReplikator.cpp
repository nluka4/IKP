#include "ProcesZaCuvanje.h"
#include <stdio.h>

// TRP: prima logovanja sa drugog racunara.
DWORD WINAPI NitTRP(LPVOID proces)
{
    // TODO: PrimiIsporuku u petlji
    //   msgId <= poslednji obradjen -> duplikat, samo ponovo potvrditi
    //   inace ntohll za vreme, NizLogovanja_Dodaj, pa TEK ONDA PotvrdiPoruku
    return 0;
}
