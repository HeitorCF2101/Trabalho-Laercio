// Autor: Heitor

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "include/contarRegistrosAtivos.h"
#include "include/tipos.h"

size_t contarRegistrosAtivos(const char* p_arquivo){

    size_t quantidade = 0;

    FILE* arquivoAberto = fopen(p_arquivo, "rb");
    if(arquivoAberto == NULL){
        perror("Erro ao abrir o Arquivo");
        return 0;
    }

    Medico dadoLido;

    while(fread(&dadoLido, sizeof(Medico), 1, arquivoAberto) == 1){
        quantidade++;
    }

    fclose(arquivoAberto);
    return quantidade;

}