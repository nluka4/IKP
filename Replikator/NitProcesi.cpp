#include "Replikator.h"
#include <stdio.h>

// TP: prihvata procese za cuvanje i obradjuje njihove zahteve.
DWORD WINAPI NitTP(LPVOID replikator)
{
    // TODO: select() sa timeout-om nad listen soketom i soketima svih procesa
    //
    // nova veza            -> accept, zapamtiti soket (jos nema red)
    // MSG_CONNECT          -> NadjiIliNapraviRed
    //                         red vec ima proces ili je proces vec zakacen -> odgovor sa greskom
    //                         red je nov -> StaviZaSlanje(REP_CREATE_QUEUE)
    //                         MSG_CONNECT_ODGOVOR
    // MSG_SEND             -> StaviZaSlanje(REP_DATA)
    // MSG_GET              -> spreman = true, ZakaziIsporuku
    // MSG_ACK              -> KruzniBafer_UkloniDo nad redom tog procesa
    // recv 0 ili greska    -> otkaciti proces, spreman = false, poslednjiPoslatId = 0
    //                         red i nepotvrdjene poruke OSTAJU
    return 0;
}
