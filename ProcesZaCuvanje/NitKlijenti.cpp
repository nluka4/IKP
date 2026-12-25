#include "ProcesZaCuvanje.h"
#include <stdio.h>
#include <time.h>

// TK: prihvata klijente i belezi njihova logovanja.
DWORD WINAPI NitTK(LPVOID proces)
{
    // TODO: select() nad listen soketom i soketima klijenata
    // MSG_LOGIN -> obezbediti '\0' na kraju username-a, vreme = time(NULL)
    //              NizLogovanja_Dodaj
    //              SendMessage(queueName, &podatak, sizeof(podatak)), vreme kroz htonll
    // recv 0    -> closesocket i izbaciti klijenta iz skupa
    return 0;
}
