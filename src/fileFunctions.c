#include <stdio.h>
#include <string.h>


#include "include/fileFunction.h"
#include "include/tipos.h"
#include "include/contarRegistrosAtivos.h"

int escreverRegistro(const char* p_caminhoArquivo, Medico* p_itens, size_t qtd){

    FILE* ptrArquivo = fopen(p_caminhoArquivo, "ab");

    if(ptrArquivo == NULL){
        perror("Erro ao abrir arquivo para escrita!\n");
        return -1;
    }

    size_t gravados = fwrite(p_itens, sizeof(Medico), qtd, ptrArquivo + contarRegistrosAtivos(p_caminhoArquivo));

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

int buscarRegistros(const char* p_arquivo, const char* p_input_buscar){

    FILE* ptrArquivo = fopen(p_arquivo, "rb");
    if(ptrArquivo == NULL){
        perror("Erro ao abrir arquivo para leitura!\n");
        return -1;
    }

    Medico medico;
    int indice = 0;
    while(fread(&medico, sizeof(Medico), 1, ptrArquivo) == 1){
        if(strcmp(medico.nome, p_input_buscar) == 0){
            printf("Registro encontrado no índice %d:\n", indice);
            printf("CRM: %d; Nome: %s; Data de nascimento: %d/%d/%d; Especialidade: %s; Telefone: %s\n",
                   medico.CRM, medico.nome, medico.data_nascimento.dia, medico.data_nascimento.mes,
                   medico.data_nascimento.ano, medico.especialidade, medico.telefone);
            fclose(ptrArquivo);
            return indice;
        }
        indice++;
    }

    printf("Registro não encontrado.\n");
    fclose(ptrArquivo);
    return -1;

}
