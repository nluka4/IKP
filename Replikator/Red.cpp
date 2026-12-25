#include "Replikator.h"
#include <stdlib.h>
#include <string.h>

Red* Red_Napravi(const char* queueName)
{
    // TODO: malloc, ime, INVALID_SOCKET, KruzniBafer_Init, obe kriticne sekcije
    return NULL;
}

void Red_Unisti(void* red)
{
    // TODO: zatvoriti soket ako postoji, unistiti bafer i kriticne sekcije, free
}

Red* NadjiIliNapraviRed(Replikator* r, const char* queueName, bool* napravljen)
{
    // TODO: trazenje i dodavanje moraju biti u istoj kriticnoj sekciji,
    //       inace TP i TR mogu istovremeno da naprave isti red
    return NULL;
}
