#pragma once
// Aplikativni protokol: [Zaglavlje][telo poruke], detaljno u docs/protokol.md.
// Svi celi brojevi putuju u mreznom redosledu bajtova (htonl/htonll pre slanja).
#include <stdint.h>

#define MAX_IME_REDA   64      // zajedno sa '\0'
#define MAX_USERNAME   64      // zajedno sa '\0'
#define MAX_PORUKA     1024    // najveca korisna poruka u bajtovima

typedef enum {
    // klijent -> proces za cuvanje
    MSG_LOGIN = 1,              // telo: TeloLogin

    // proces za cuvanje <-> replikator
    MSG_CONNECT = 10,           // telo: TeloConnect
    MSG_CONNECT_ODGOVOR = 11,   // telo: TeloConnectOdgovor
    MSG_SEND = 12,              // telo: bajtovi poruke (red je odredjen Connect-om)
    MSG_GET = 13,               // bez tela
    MSG_ISPORUKA = 14,          // telo: TeloIsporuka + bajtovi poruke
    MSG_ACK = 15,               // telo: TeloAck

    // replikator <-> replikator
    REP_CREATE_QUEUE = 20,      // telo: TeloReplikacija
    REP_DATA = 21,              // telo: TeloReplikacija + bajtovi poruke
    REP_ACK = 22                // telo: TeloAck
} TipPoruke;

typedef enum {
    CONNECT_OK = 0,
    CONNECT_RED_ZAUZET = 1,     // na red je vec zakacen drugi proces
    CONNECT_VEC_ZAKACEN = 2,    // ovaj proces je vec zakacen na neki red
    CONNECT_GRESKA = 3
} StatusConnect;

// pack(1): bez dopune, da raspored bajtova bude isti na obe strane veze.
#pragma pack(push, 1)

typedef struct {
    uint8_t  tip;               // TipPoruke
    uint32_t duzina;            // broj bajtova tela, bez zaglavlja
} Zaglavlje;

typedef struct {
    char username[MAX_USERNAME];
} TeloLogin;

typedef struct {
    char queueName[MAX_IME_REDA];
} TeloConnect;

typedef struct {
    uint8_t status;             // StatusConnect
} TeloConnectOdgovor;

typedef struct {
    uint32_t msgId;
} TeloIsporuka;

typedef struct {
    uint32_t msgId;
} TeloAck;

typedef struct {
    char     queueName[MAX_IME_REDA];
    uint32_t msgId;
} TeloReplikacija;

// Sadrzaj koji proces salje kroz SendMessage nakon svakog logovanja klijenta.
typedef struct {
    char    username[MAX_USERNAME];
    int64_t vremeLogovanja;     // sekunde od 1.1.1970. (time)
} PodatakLogovanja;

#pragma pack(pop)
