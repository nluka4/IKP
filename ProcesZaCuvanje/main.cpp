#include "ProcesZaCuvanje.h"
#include <stdio.h>

// ProcesZaCuvanje.exe <queueName> <portKlijenata> <adresaReplikatora> <portReplikatora>
int main(int argc, char* argv[])
{
    if (argc != 5)
    {
        printf("Upotreba: ProcesZaCuvanje.exe <queueName> <portKlijenata> "
               "<adresaReplikatora> <portReplikatora>\n");
        return 1;
    }

    // TODO: InicijalizujMrezu, NizLogovanja_Init
    // TODO: OtvoriVezu, Connect(queueName); ako je red zauzet, ispisati poruku i izaci
    // TODO: pokrenuti NitTRP, pozvati GetMessages(), pa pokrenuti NitTK
    // TODO: meni: ispis logovanja, broj logovanja, kraj
    // TODO: uredno gasenje
    printf("Proces za cuvanje: jos nije implementirano.\n");
    return 0;
}
