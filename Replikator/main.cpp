#include "Replikator.h"
#include <stdio.h>
#include <string.h>

// Replikator A: Replikator.exe <portProcesa> slusaj <portReplikatora>
// Replikator B: Replikator.exe <portProcesa> povezi <adresaA> <portReplikatora>
static bool ProcitajPodesavanja(int argc, char* argv[], Podesavanja* p)
{
    // TODO: popuniti p iz argumenata
    return false;
}

int main(int argc, char* argv[])
{
    Podesavanja podesavanja;
    memset(&podesavanja, 0, sizeof(podesavanja));

    if (!ProcitajPodesavanja(argc, argv, &podesavanja))
    {
        printf("Upotreba:\n");
        printf("  Replikator.exe <portProcesa> slusaj <portReplikatora>\n");
        printf("  Replikator.exe <portProcesa> povezi <adresa> <portReplikatora>\n");
        return 1;
    }

    // TODO: InicijalizujMrezu, inicijalizacija strukture Replikator, ThreadPool_Init
    // TODO: pokrenuti NitTP, NitTS i NitTR
    // TODO: cekati taster za kraj, pa uredno gasenje:
    //       radi = 0, probuditi niti, sacekati ih, ThreadPool_Ugasi, osloboditi redove i bafere
    return 0;
}
