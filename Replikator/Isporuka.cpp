#include "Replikator.h"
#include <stdlib.h>

void ZakaziIsporuku(Replikator* r, Red* red)
{
    // TODO: pod csRed proveriti spreman, !isporukaUToku i da li ima neposlatih poruka;
    //       postaviti isporukaUToku = true, pa ThreadPool_Dodaj(IsporuciPoruke)
}

void IsporuciPoruke(void* posaoIsporuke)
{
    // TODO: dok ima poruka sa msgId > poslednjiPoslatId:
    //         pod csRed kopirati poruku i soket
    //         pod csSoket poslati MSG_ISPORUKA
    //       isporukaUToku = false postaviti u istoj csRed u kojoj je utvrdjeno da nema vise poruka
    //       Poruka se uklanja iz reda tek kada proces posalje MSG_ACK (radi TP).
}
