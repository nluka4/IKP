#include "Mreza.h"

bool InicijalizujMrezu()
{
    // TODO: WSAStartup(MAKEWORD(2, 2), ...)
    return false;
}

void UgasiMrezu()
{
    // TODO: WSACleanup
}

SOCKET NapraviServerSoket(const char* port)
{
    // TODO: getaddrinfo (AI_PASSIVE), socket, bind, listen; na svakoj gresci osloboditi zauzeto
    return INVALID_SOCKET;
}

SOCKET PoveziSe(const char* adresa, const char* port)
{
    // TODO: getaddrinfo, socket, connect
    return INVALID_SOCKET;
}

int PosaljiSve(SOCKET s, const char* podaci, int n)
{
    // TODO: petlja oko send, jer send sme da posalje manje od n bajtova
    return SOCKET_ERROR;
}

int PrimiSve(SOCKET s, char* bafer, int n)
{
    // TODO: petlja oko recv (recvAll sa vezbi 3), jer je TCP tok bajtova
    return SOCKET_ERROR;
}

bool PosaljiPoruku(SOCKET s, TipPoruke tip,
                   const void* deo1, int duzina1,
                   const void* deo2, int duzina2)
{
    // TODO: popuniti Zaglavlje (htonl za duzinu), poslati zaglavlje pa delove tela
    return false;
}

int PrimiPoruku(SOCKET s, TipPoruke* tip, char* telo, int velicinaBafera)
{
    // TODO: primiti Zaglavlje, ntohl, proveriti duzinu, primiti telo
    return -1;
}
