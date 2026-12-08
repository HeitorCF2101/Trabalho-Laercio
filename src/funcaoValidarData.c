// Autora: Júlia

#include "include/funcaoValidarData.h"

#include <stdio.h>

int Validar_data(int dia, int mes, int ano)
{
    if(dia <= 0 || mes <= 0 || mes >12)
    {
        printf("Data inválida !!");
        return 1;
    }
    else 
    {
        if((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia == 31)
        {
            printf("Data invalida !!");
            return 1;
        }
        else
        {
            if((mes == 2 && dia >=30 && (ano%4 == 0 || (ano%100 == 0 && ano%400 == 0))) || (mes == 2 && dia >=29))
            {
                printf("Data invalida !!");
                return 1;
            }
        }
    }

    return 0;
}