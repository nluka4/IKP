#pragma once
// Zajednicko stanje replikatora i funkcije njegovih niti.
#include "../Common/Mreza.h"
#include "../Common/KruzniBafer.h"
#include "../Common/HashMapa.h"
#include "../Common/ThreadPool.h"

#define BROJ_NITI_POOLA     4
#define POCETNI_KAPACITET   16
#define VELICINA_MAPE       101

// Jedan red poruka na ovom replikatoru: vrednost u hash mapi, kljuc je queueName.
typedef struct {
    char             queueName[MAX_IME_REDA];
    SOCKET           acceptedSocket;    // INVALID_SOCKET kada proces nije zakacen
    bool             spreman;           // proces je pozvao GetMessages, sme da mu se salje
    bool             isporukaUToku;     // jedan radnik po redu, da se ocuva redosled
    uint32_t         poslednjiPoslatId; // poslato procesu, ceka se njegov ACK
    KruzniBafer      poruke;            // poruke ZA proces, do njegovog ACK-a
    CRITICAL_SECTION csRed;             // stiti sva polja iznad; ne drzati je tokom send
    CRITICAL_SECTION csSoket;           // jedan send u trenutku na acceptedSocket
} Red;

typedef struct {
    // redovi
    HashMapa         redovi;
    CRITICAL_SECTION csRedovi;          // stiti samo mapu

    // poruke za drugi replikator, do njegovog ACK-a
    KruzniBafer      zaSlanje;
    int              brojPoslatih;      // prvih N u baferu je poslato, a nije potvrdjeno
    uint32_t         sledeciMsgId;
    CRITICAL_SECTION csSlanje;          // stiti zaSlanje, brojPoslatih, sledeciMsgId, ackZaSlanje
    HANDLE           semSlanje;         // budi TS: nova poruka, ACK za slanje ili gasenje

    // prijem od drugog replikatora
    uint32_t         poslednjiPrimljenId; // za odbacivanje duplikata posle ponovnog slanja
    uint32_t         ackZaSlanje;         // najveci msgId koji TS treba da potvrdi, 0 = nista

    SOCKET           soketReplikatora;
    ThreadPool       pool;
    volatile LONG    radi;
} Replikator;

// Podesavanja iz komandne linije.
typedef struct {
    const char* portProcesa;        // na njemu TP slusa procese za cuvanje
    bool        slusaReplikatora;   // true: ceka vezu drugog replikatora, false: povezuje se
    const char* adresaReplikatora;  // koristi se samo kada slusaReplikatora == false
    const char* portReplikatora;
} Podesavanja;

// --- Red.cpp ---
Red* Red_Napravi(const char* queueName);
void Red_Unisti(void* red);

// Nalazi red ili ga pravi, atomski pod csRedovi. *napravljen kaze da li je nov.
Red* NadjiIliNapraviRed(Replikator* r, const char* queueName, bool* napravljen);

// --- NitProcesi.cpp, NitSlanje.cpp, NitPrijem.cpp ---
DWORD WINAPI NitTP(LPVOID replikator);  // veze i zahtevi lokalnih procesa, select()
DWORD WINAPI NitTS(LPVOID replikator);  // jedina salje drugom replikatoru
DWORD WINAPI NitTR(LPVOID replikator);  // jedina prima od drugog replikatora

// Dodeljuje msgId i stavlja poruku u bafer za drugi replikator, pa budi TS.
bool StaviZaSlanje(Replikator* r, TipPoruke tip, const char* queueName,
                   const char* podaci, int velicina);

// --- Isporuka.cpp ---
typedef struct {
    Replikator* replikator;
    Red*        red;
} PosaoIsporuke;

// Ako je proces spreman, ima poruka i isporuka nije u toku, predaje posao thread pool-u.
void ZakaziIsporuku(Replikator* r, Red* red);
void IsporuciPoruke(void* posaoIsporuke);   // posao koji izvrsava radnik iz pool-a
