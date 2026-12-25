# Dizajn

## Dijagram

```mermaid
flowchart LR
    subgraph RA_SIDE["Računar A (original)"]
        direction LR
        K1["Klijent"]
        K2["Klijent"]

        subgraph PA["Proces za čuvanje A (red Q1)"]
            direction TB
            TK(("TK<br/>select()"))
            TRP(("TRP"))
            LOG[("Niz logovanja<br/>- username<br/>- vreme logovanja<br/>- kritična sekcija")]
            TK --> LOG
            TRP --> LOG
        end

        subgraph RA["Replikator A"]
            direction TB
            TP(("TP<br/>select()"))
            HM[("HashMapa redova<br/>ključ: queueName<br/>- acceptedSocket procesa<br/>- kritična sekcija<br/>- proširivi kružni bafer<br/>  poruka za proces")]
            KB[("Proširivi kružni bafer<br/>poruke za drugi replikator<br/>čuvaju se do ACK-a")]
            TS(("TS"))
            TR(("TR"))
            POOL(("Thread pool<br/>isporuka procesima"))

            TP -->|"Connect: nađi ili napravi red"| HM
            TP -->|"SendMessage: upiši"| KB
            KB --> TS
            TR -->|"CREATE_QUEUE: napravi kopiju reda<br/>DATA: upiši poruku u red"| HM
            TR -->|"red ima proces: predaj zahtev"| POOL
            POOL -->|"send pod kritičnom<br/>sekcijom reda"| HM
        end
    end

    subgraph RB_SIDE["Računar B (kopija)"]
        direction RL
        K3["Klijent"]
        K4["Klijent"]

        subgraph PB["Proces za čuvanje B (red Q1)"]
            direction TB
            TK_B(("TK<br/>select()"))
            TRP_B(("TRP"))
            LOG_B[("Niz logovanja<br/>- username<br/>- vreme logovanja<br/>- kritična sekcija")]
            TK_B --> LOG_B
            TRP_B --> LOG_B
        end

        subgraph RB["Replikator B"]
            direction TB
            TP_B(("TP<br/>select()"))
            HM_B[("HashMapa redova<br/>ključ: queueName<br/>- acceptedSocket procesa<br/>- kritična sekcija<br/>- proširivi kružni bafer<br/>  poruka za proces")]
            KB_B[("Proširivi kružni bafer<br/>poruke za drugi replikator<br/>čuvaju se do ACK-a")]
            TS_B(("TS"))
            TR_B(("TR"))
            POOL_B(("Thread pool<br/>isporuka procesima"))

            TP_B -->|"Connect: nađi ili napravi red"| HM_B
            TP_B -->|"SendMessage: upiši"| KB_B
            KB_B --> TS_B
            TR_B -->|"CREATE_QUEUE: napravi kopiju reda<br/>DATA: upiši poruku u red"| HM_B
            TR_B -->|"red ima proces: predaj zahtev"| POOL_B
            POOL_B -->|"send pod kritičnom<br/>sekcijom reda"| HM_B
        end
    end

    %% Računar A: klijenti i proces <-> replikator
    K1 -->|"- username"| TK
    K2 -->|"- username"| TK
    TK -->|"Connect: queueName<br/>SendMessage: queueName,<br/>poruka(username, vreme), size<br/>GetMessages"| TP
    POOL -->|"- msgId<br/>- poruka"| TRP
    TRP -->|"ACK: msgId"| TP

    %% Računar B: klijenti i proces <-> replikator
    K3 -->|"- username"| TK_B
    K4 -->|"- username"| TK_B
    TK_B -->|"Connect: queueName<br/>SendMessage: queueName,<br/>poruka(username, vreme), size<br/>GetMessages"| TP_B
    POOL_B -->|"- msgId<br/>- poruka"| TRP_B
    TRP_B -->|"ACK: msgId"| TP_B

    %% Veza replikatora (jedna TCP veza, oba smera)
    TS ==>|"CREATE_QUEUE: queueName<br/>DATA: queueName, msgId, poruka<br/>ACK: queueName, msgId"| TR_B
    TS_B ==>|"CREATE_QUEUE: queueName<br/>DATA: queueName, msgId, poruka<br/>ACK: queueName, msgId"| TR
```

## Niti

| Nit | Proces | Posao |
|---|---|---|
| TK | proces za čuvanje | `select()` nad klijentima, upis logovanja, `SendMessage` |
| TRP | proces za čuvanje | prima isporuke, upisuje ih i šalje ACK |
| TP | replikator | `select()` nad procesima: Connect, SendMessage, GetMessages, ACK |
| TS | replikator | jedina šalje drugom replikatoru |
| TR | replikator | jedina prima od drugog replikatora i održava vezu |
| Thread pool | replikator | isporuka poruka procesima, da spor proces ne zaustavi TR |

## Preciziranja u odnosu na dijagram

1. **REP_ACK znači „upisano u red na drugom replikatoru”**, a ne „proces je primio”. Bafer za drugi
   replikator je zajednički za sve redove, pa bi inače red bez zakačenog procesa blokirao uklanjanje
   poruka svih ostalih redova.
2. **CREATE_QUEUE nosi `msgId`** i čuva se do ACK-a kao i DATA, da se ne izgubi pri prekidu veze.
3. **REP_ACK nema `queueName`**, jer `msgId` dodeljuje replikator i jedinstven je za celu vezu.
4. **Red ima dve kritične sekcije**: `csRed` za podatke i `csSoket` za slanje. Sa jednom bi TR čekao
   završetak `send`-a sporom procesu.
5. **Najviše jedan radnik isporučuje poruke jednog reda** (`isporukaUToku`), inače se redosled gubi.
6. **Automatska isporuka počinje tek posle GetMessages** (`spreman`), da se nova poruka ne pošalje pre starih.
7. **TR ne šalje ACK sam**, već ga prepušta niti TS, pa na taj soket uvek piše jedna nit.

## Pravila zaključavanja

- Redosled zaključavanja: `csRedovi`, zatim `csRed`. Nikad obrnuto.
- `csSlanje` i `csSoket` se ne uzimaju dok se drži neka druga sekcija.
- Dok se drže `csRedovi`, `csRed` ili `csSlanje` nema `send`, `recv`, `printf` ni čekanja na semafor.

## Otvorena pitanja

- **Restart replikatora.** Poruke su samo u memoriji, pa se gube njegovim gašenjem. Uz to `msgId` ponovo
  kreće od 1, pa bi druga strana nove poruke odbacila kao duplikate. Moguće rešenje: pri uspostavi veze
  razmeniti identifikator pokretanja i, ako je nov, resetovati `poslednjiPrimljenId` (slično i u TRP).
  Proveriti sa asistentom da li se restart replikatora uopšte očekuje.
- **Istorija posle restarta procesa.** Proces ponovo dobija samo nepotvrđene poruke; niz logovanja je u memoriji.
