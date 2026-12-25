#include "Replikator.h"
#include <stdio.h>

bool StaviZaSlanje(Replikator* r, TipPoruke tip, const char* queueName,
                   const char* podaci, int velicina)
{
    // TODO: pod csSlanje: msgId = sledeciMsgId++, KruzniBafer_Dodaj; zatim ReleaseSemaphore
    return false;
}

// TS: jedina nit koja salje na soket drugog replikatora.
DWORD WINAPI NitTS(LPVOID replikator)
{
    // TODO: cekati semSlanje, pa:
    //   1. ako je ackZaSlanje != 0, poslati REP_ACK
    //   2. slati poruke od indeksa brojPoslatih nadalje i uvecavati brojPoslatih
    // Poruku kopirati pod csSlanje, a send pozvati tek po izlasku iz nje.
    // Poruka se NE uklanja posle slanja, vec tek kada TR primi REP_ACK.
    // Dok nema veze sa drugim replikatorom, poruke ostaju u baferu.
    return 0;
}
