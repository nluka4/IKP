#include "Replikator.h"
#include <stdio.h>

// TR: jedina nit koja prima sa soketa drugog replikatora; odrzava i samu vezu.
DWORD WINAPI NitTR(LPVOID replikator)
{
    // TODO: uspostaviti vezu (accept ili connect, zavisno od podesavanja);
    //       posle prekida pokusati ponovo, postaviti brojPoslatih = 0 i probuditi TS
    //
    // msgId <= poslednjiPrimljenId -> duplikat: ne upisivati, ali ponovo potvrditi
    // REP_CREATE_QUEUE             -> NadjiIliNapraviRed (postojeci red nije greska)
    //                                 ne prosledjivati CREATE nazad, inace nastaje petlja
    // REP_DATA                     -> upisati u red pod csRed, pa ZakaziIsporuku
    // posle upisa                  -> ackZaSlanje = msgId, probuditi TS
    // REP_ACK                      -> KruzniBafer_UkloniDo nad zaSlanje, umanjiti brojPoslatih
    return 0;
}
