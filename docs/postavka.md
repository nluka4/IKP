# Postavka zadatka

Zadatak 16, Replication. Zahtevi su prepričani iz teksta zadatka i numerisani da bi mogli da se prate.

## Zahtevi

| # | Zahtev | Gde se rešava |
|---|---|---|
| Z1 | Parovi procesa na dva računara (original i kopija) razmenjuju poruke preko odvojenih redova, po jedan za svaki par | `Replikator` |
| Z2 | Proces se kači na tačno jedan red, a na red na jednom servisu najviše jedan proces | `NitProcesi.cpp` |
| Z3 | Na proces se kači jedan ili više korisnika | `NitKlijenti.cpp` |
| Z4 | Proces pamti username i vreme logovanja svakog klijenta | `NizLogovanja` |
| Z5 | `Connect(char* queueName)`: ako red ne postoji, pravi se on i njegova kopija na drugom replikatoru | `ReplikacijaApi`, `REP_CREATE_QUEUE` |
| Z6 | `SendMessage(void* queueName, void* message, int messageSize)`: poziva se nakon svakog logovanja | `ReplikacijaApi`, `NitKlijenti.cpp` |
| Z7 | `GetMessages()`: obavezno pri startovanju procesa, preuzima ranije sačuvane poruke | `ReplikacijaApi`, `Isporuka.cpp` |
| Z8 | Pouzdan transport: poruka se sklanja sa reda tek kada je isporučena | ACK, `KruzniBafer_UkloniDo` |
| Z9 | Ako odredište ne postoji, poruka se čuva dok se ono ne pojavi | `Red.poruke`, `Replikator.zaSlanje` |
| Z10 | Test na malom i velikom broju podataka (oko 10.000), dokumentovan | [testiranje.md](testiranje.md) |
