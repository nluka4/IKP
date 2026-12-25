# Protokol

TCP je tok bajtova, pa svaka poruka počinje zaglavljem koje određuje njenu granicu:

```
[tip 1 B][duzina 4 B][telo: duzina bajtova]
```

Strukture su u `Common/Protokol.h`, sa `#pragma pack(1)`. Celi brojevi su na mreži u Big Endian redosledu.

| Tip | Smer | Telo |
|---|---|---|
| `MSG_LOGIN` | klijent → proces | username |
| `MSG_CONNECT` | proces → replikator | queueName |
| `MSG_CONNECT_ODGOVOR` | replikator → proces | status |
| `MSG_SEND` | proces → replikator | poruka |
| `MSG_GET` | proces → replikator | prazno |
| `MSG_ISPORUKA` | replikator → proces | msgId, poruka |
| `MSG_ACK` | proces → replikator | msgId |
| `REP_CREATE_QUEUE` | replikator → replikator | queueName, msgId |
| `REP_DATA` | replikator → replikator | queueName, msgId, poruka |
| `REP_ACK` | replikator → replikator | msgId |

## Put jedne poruke

```mermaid
sequenceDiagram
    participant K as Klijent
    participant PA as Proces A
    participant RA as Replikator A
    participant RB as Replikator B
    participant PB as Proces B
    K->>PA: MSG_LOGIN
    PA->>PA: upis u niz logovanja
    PA->>RA: MSG_SEND
    RA->>RA: bafer za drugi replikator, dodeljen msgId
    RA->>RB: REP_DATA
    RB->>RB: upis u red Q1
    RB->>RA: REP_ACK
    RA->>RA: uklanja poruku iz svog bafera
    Note over RB,PB: čeka se dok proces B nije spreman
    RB->>PB: MSG_ISPORUKA
    PB->>PB: upis u niz logovanja
    PB->>RB: MSG_ACK
    RB->>RB: uklanja poruku iz reda Q1
```

## Pravila

- Potvrda se šalje tek **posle** upisa poruke, nikad pre.
- ACK je kumulativan: potvrđuje sve poruke do tog `msgId`. To važi jer jedna TCP veza čuva redosled.
- Nakon prekida veze nepotvrđene poruke se šalju ponovo, pa primalac duplikate prepoznaje po `msgId`.
