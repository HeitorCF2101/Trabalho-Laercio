#include <stdio.h>
#include <string.h>


#include "include/fileFunction.h"
#include "include/tipos.h"

int escreverRegistro(const char* p_caminhoArquivo, Medico* p_itens, size_t qtd){

    FILE* ptrArquivo = fopen(p_caminhoArquivo, "wb");

    if(ptrArquivo == NULL){
        perror("Erro ao abrir arquivo para escrita!\n");
        return -1;
    }

    size_t gravados = fwrite(p_itens, sizeof(Medico), qtd, ptrArquivo);

    if(gravados != qtd){
        perror("Erro ao gravar todos os medicos");
        return -1;
    }

    if (fclose(ptrArquivo) != 0) {
        perror("Erro ao fechar arquivo apos escrita");
        return -1;
    }

    return 0;

}

int lerRegistrosIndice(const char* p_caminhoArquivo, long p_indice, Medico* p_alvo){
    FILE* ptrArquivo = fopen(p_caminhoArquivo, "rb");
    if(ptrArquivo == NULL){
        perror("Erro ao abrir arquivo para leitura!\n");
        return -1;
    }

    if(fseek(ptrArquivo, p_indice * (long) sizeof(Medico), SEEK_SET) != 0){
        perror("Erro ao posicionar com fseek");
        fclose(ptrArquivo);
        return -1;
    }

    if(fread(p_alvo, sizeof(Medico), 1, ptrArquivo) != 1){
        if(feof(ptrArquivo)){
            fprintf(stderr, "Indice %ld fora do tamanho do arquivo.\n", p_indice);
        }
        else {
            perror("Erro ao ler registro");
        }
        fclose(ptrArquivo);
        return -1;
    }

    fclose(ptrArquivo);
    return 0;
}