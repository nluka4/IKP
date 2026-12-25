# Testiranje

Rezultati se upisuju nakon implementacije. Prazno polje znači da test nije izvršen.

## Funkcionalni scenariji

| # | Scenario | Očekivano | Rezultat |
|---|---|---|---|
| T1 | Jedan klijent se uloguje na proces A | Logovanje je u nizovima A i B | |
| T2 | Klijenti se loguju istovremeno na A i B | Oba niza sadrže sva logovanja | |
| T3 | Proces B ne radi, 10 logovanja na A, zatim se pokrene B | B posle `GetMessages` ima svih 10, istim redosledom | |
| T4 | Drugi proces pokuša da se zakači na zauzet red | Odbijen, prvi radi normalno | |
| T5 | Dva para procesa, redovi Q1 i Q2 | Poruke se ne mešaju između redova | |
| T6 | Q1 nema proces na B, a Q2 ima | Q2 radi bez zastoja | |
| T7 | Proces B se ugasi usred isporuke i ponovo pokrene | Nijedna nepotvrđena poruka nije izgubljena | |
| T8 | Prekid veze između replikatora i ponovno povezivanje | Nema izgubljenih ni duplih poruka | |

## Opterećenje

Pokretanje: `Klijent.exe 127.0.0.1 7001 test <broj>`

| Broj poruka | Primljeno na B | Duplikata | Trajanje [ms] | Poruka/s |
|---:|---:|---:|---:|---:|
| 10 | | | | |
| 100 | | | | |
| 1.000 | | | | |
| 10.000 | | | | |
| 10.000 (B pokrenut naknadno) | | | | |

## Resursi

Performance Monitor, brojači procesa `Replikator`. Merenje raditi u Release konfiguraciji.
Ako vrednosti rastu iz ponavljanja u ponavljanje, negde curi memorija ili handle.

| Trenutak | Private Bytes | Handle Count | Thread Count |
|---|---:|---:|---:|
| Posle pokretanja | | | |
| Posle 10.000 poruka | | | |
| Posle drugih 10.000 | | | |
| Posle trećih 10.000 | | | |

## Zaključak

_Upisati nakon merenja._
