// Testovi struktura podataka, bez mreze. Scenariji celog sistema su u docs/testiranje.md.
#include "../Common/KruzniBafer.h"
#include "../Common/HashMapa.h"
#include "../Common/ThreadPool.h"
#include <stdio.h>

typedef enum { TEST_PROSAO, TEST_PAO, TEST_NIJE_NAPISAN } RezultatTesta;
typedef RezultatTesta (*FunkcijaTesta)();

typedef struct {
    const char*   naziv;
    FunkcijaTesta funkcija;
} Test;

static RezultatTesta BaferCuvaRedosled()
{
    // TODO: dodati 3 poruke, Pogledaj(0..2) mora vratiti isti redosled
    return TEST_NIJE_NAPISAN;
}

static RezultatTesta BaferSeSiriKadaJePrelomljen()
{
    // TODO: napuniti, ukloniti deo sa pocetka, dopuniti preko kraja niza, pa izazvati sirenje
    return TEST_NIJE_NAPISAN;
}

static RezultatTesta BaferUklanjaSamoPotvrdjene()
{
    // TODO: msgId 1..5, UkloniDo(3) -> ostaju 4 i 5; ponovljen UkloniDo(3) uklanja 0
    return TEST_NIJE_NAPISAN;
}

static RezultatTesta MapaRadiSaKolizijama()
{
    // TODO: tabela velicine 1, vise kljuceva, svaki se mora naci
    return TEST_NIJE_NAPISAN;
}

static RezultatTesta MapaOdbijaDupliKljuc()
{
    // TODO: drugi Dodaj sa istim kljucem vraca false i ne menja vrednost
    return TEST_NIJE_NAPISAN;
}

static RezultatTesta PoolIzvrsavaSvePoslove()
{
    // TODO: 10.000 poslova sa InterlockedIncrement, na kraju brojac mora biti 10.000
    return TEST_NIJE_NAPISAN;
}

int main()
{
    static const Test testovi[] = {
        { "Bafer cuva redosled",               BaferCuvaRedosled },
        { "Bafer se siri kada je prelomljen",  BaferSeSiriKadaJePrelomljen },
        { "Bafer uklanja samo potvrdjene",     BaferUklanjaSamoPotvrdjene },
        { "Mapa radi sa kolizijama",           MapaRadiSaKolizijama },
        { "Mapa odbija dupli kljuc",           MapaOdbijaDupliKljuc },
        { "Pool izvrsava sve poslove",         PoolIzvrsavaSvePoslove },
    };
    static const char* oznake[] = { "PROSAO", "PAO", "NIJE NAPISAN" };

    int pali = 0;
    for (int i = 0; i < (int)(sizeof(testovi) / sizeof(testovi[0])); i++)
    {
        RezultatTesta r = testovi[i].funkcija();
        printf("[%-12s] %s\n", oznake[r], testovi[i].naziv);
        if (r == TEST_PAO)
            pali++;
    }
    return pali;
}
