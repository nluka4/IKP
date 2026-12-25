#pragma once
// Interfejs servisa iz postavke zadatka. Proces je zakacen na najvise jedan red,
// pa biblioteka interno pamti jednu vezu ka svom replikatoru.
#include "../Common/Mreza.h"

// windows.h definise SendMessage kao makro (SendMessageA/W), a ime je zadato postavkom.
#undef SendMessage

// Uspostavlja TCP vezu ka lokalnom replikatoru. Poziva se pre Connect.
bool OtvoriVezu(const char* adresa, const char* port);
void ZatvoriVezu();

// Kaci proces na red. Red se pravi na oba replikatora ako ne postoji.
StatusConnect Connect(char* queueName);

// Salje poruku paru na drugom racunaru. queueName mora biti red iz Connect-a.
bool SendMessage(void* queueName, void* message, int messageSize);

// Trazi sve sacuvane poruke. One stizu asinhrono, prima ih nit TRP.
bool GetMessages();

// Za nit TRP: ceka sledecu isporuku. Vraca velicinu poruke ili -1 za prekid veze.
int  PrimiIsporuku(uint32_t* msgId, void* bafer, int velicinaBafera);
bool PotvrdiPoruku(uint32_t msgId);
