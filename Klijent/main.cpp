#include "../Common/Mreza.h"
#include <stdio.h>

// Klijent.exe <adresaProcesa> <portProcesa> <username> [brojLogovanja]
// brojLogovanja sluzi za testiranje opterecenja, podrazumevano 1.
int main(int argc, char* argv[])
{
    if (argc < 4 || argc > 5)
    {
        printf("Upotreba: Klijent.exe <adresaProcesa> <portProcesa> <username> [brojLogovanja]\n");
        return 1;
    }

    // TODO: InicijalizujMrezu, PoveziSe
    // TODO: brojLogovanja puta poslati MSG_LOGIN (uz broj > 1 dodati redni broj na username)
    // TODO: shutdown(SD_SEND), closesocket, UgasiMrezu
    printf("Klijent: jos nije implementirano.\n");
    return 0;
}
