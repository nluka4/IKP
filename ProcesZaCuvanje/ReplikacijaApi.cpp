#include "ReplikacijaApi.h"

// TODO: static SOCKET, ime zakacenog reda i kriticna sekcija za slanje
//       (TK salje MSG_SEND, a TRP salje MSG_ACK na isti soket)

bool OtvoriVezu(const char* adresa, const char* port)
{
    // TODO: PoveziSe
    return false;
}

void ZatvoriVezu()
{
    // TODO: shutdown, closesocket
}

StatusConnect Connect(char* queueName)
{
    // TODO: poslati MSG_CONNECT i sacekati MSG_CONNECT_ODGOVOR (pre pokretanja TRP)
    return CONNECT_GRESKA;
}

bool SendMessage(void* queueName, void* message, int messageSize)
{
    // TODO: proveriti ime reda i velicinu (<= MAX_PORUKA), poslati MSG_SEND
    return false;
}

bool GetMessages()
{
    // TODO: poslati MSG_GET
    return false;
}

int PrimiIsporuku(uint32_t* msgId, void* bafer, int velicinaBafera)
{
    // TODO: PrimiPoruku, proveriti da je MSG_ISPORUKA, izdvojiti msgId i sadrzaj
    return -1;
}

bool PotvrdiPoruku(uint32_t msgId)
{
    // TODO: poslati MSG_ACK
    return false;
}
