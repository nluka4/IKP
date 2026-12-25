#pragma once
// Pomocne funkcije za TCP sokete (vezbe 3).

// Na Windows-u select() podrazumevano prati najvise 64 soketa.
// Mora biti definisano pre ukljucivanja winsock2.h.
#ifndef FD_SETSIZE
#define FD_SETSIZE 1024
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include "Protokol.h"

bool InicijalizujMrezu();
void UgasiMrezu();

// Vraca soket u listen rezimu ili INVALID_SOCKET.
SOCKET NapraviServerSoket(const char* port);

// Vraca povezan soket ili INVALID_SOCKET.
SOCKET PoveziSe(const char* adresa, const char* port);

// Salje svih n bajtova. Vraca n, ili SOCKET_ERROR.
int PosaljiSve(SOCKET s, const char* podaci, int n);

// Prima tacno n bajtova. Vraca n, 0 ako je veza zatvorena, ili SOCKET_ERROR.
int PrimiSve(SOCKET s, char* bafer, int n);

// Salje zaglavlje i telo. Telo moze biti iz dva dela (npr. TeloIsporuka + poruka);
// za deo koji ne postoji proslediti NULL i 0.
bool PosaljiPoruku(SOCKET s, TipPoruke tip,
                   const void* deo1, int duzina1,
                   const void* deo2, int duzina2);

// Prima zaglavlje i telo. Odbija telo vece od velicineBafera.
// Vraca duzinu tela (0 je ispravno, npr. MSG_GET), ili -1 za prekid veze i gresku.
int PrimiPoruku(SOCKET s, TipPoruke* tip, char* telo, int velicinaBafera);
