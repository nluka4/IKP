# Plan izrade

Svaka faza se može proveriti pre prelaska na sledeću. Predlog: jedan commit po stavci.

## 1. Strukture podataka
- [ ] `KruzniBafer`
- [ ] `HashMapa`
- [ ] `ThreadPool`
- [ ] testovi u projektu `Testovi`

Gotovo kada: svi testovi ispisuju `PROSAO`.

## 2. Mreža
- [ ] `InicijalizujMrezu`, `NapraviServerSoket`, `PoveziSe`
- [ ] `PosaljiSve`, `PrimiSve`
- [ ] `PosaljiPoruku`, `PrimiPoruku`

## 3. Klijent i proces za čuvanje, bez replikatora
- [ ] `Klijent`
- [ ] `NizLogovanja`
- [ ] nit TK

Gotovo kada: proces ispisuje logovanja više istovremenih klijenata.

## 4. Jedan replikator i proces
- [ ] `ReplikacijaApi`: `Connect` i odgovor
- [ ] `Red` i nit TP

Gotovo kada: drugi proces na istom redu bude odbijen.

## 5. Dva replikatora
- [ ] uspostava veze u TR
- [ ] TS i `StaviZaSlanje`
- [ ] `REP_CREATE_QUEUE`, `REP_DATA`, `REP_ACK`

Gotovo kada: poruka sa A završi u redu na B, a bafer na A ostane prazan.

## 6. Isporuka
- [ ] `ZakaziIsporuku`, `IsporuciPoruke`
- [ ] `GetMessages` i nit TRP
- [ ] `MSG_ACK`

Gotovo kada: rade scenariji T1 do T4.

## 7. Pouzdanost i završetak
- [ ] ponovno povezivanje replikatora i ponovno slanje
- [ ] uredno gašenje svih niti
- [ ] test sa 10.000 poruka i popunjen `testiranje.md`
