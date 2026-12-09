// Autor: Arthur

#include "include/funcoesArthur.h"
#include "include/contarRegistrosAtivos.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void alfabetica() {

    FILE *arquivo_ivo;

    int c = contarRegistrosAtivos("dados/dados.bin");

    Medico medicos[c];

    arquivo_ivo = fopen("dados/dados.bin", "rb");

    if (arquivo_ivo == NULL) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    fread(medicos, sizeof(Medico), c, arquivo_ivo);

    fclose(arquivo_ivo);

    // Ordenação alfabética
    Medico aux;

    for (int i = 0; i < c - 1; i++) {
        for (int j = 0; j < c - 1 - i; j++) {

            if (strcmp(medicos[j].nome, medicos[j + 1].nome) > 0) {

                aux = medicos[j];
                medicos[j] = medicos[j + 1];
                medicos[j + 1] = aux;
            }
        }
    }

    // Impressão dos médicos
    for (int i = 0; i < c; i++) {

        printf("\n--- MEDICO %d ---\n", i + 1);

        printf("CRM: %d\n", medicos[i].CRM);
        printf("Nome: %s\n", medicos[i].nome);

        printf("Data de nascimento: %02d/%02d/%04d\n",
            medicos[i].data_nascimento.dia,
            medicos[i].data_nascimento.mes,
            medicos[i].data_nascimento.ano);

        printf("Especialidade: %s\n", medicos[i].especialidade);
        printf("Telefone: %s\n", medicos[i].telefone);
    }
}


void atualizarMedico() {

    FILE *arquivo_ivo;
    Medico medico;
    int crm, encontrado = 0;

    arquivo_ivo = fopen("dados/dados.bin", "rb+");

    if (arquivo_ivo == NULL) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    printf("Digite o CRM do medico que deseja atualizar: ");
    scanf("%d", &crm);
    getchar();

    // Procura o médico pelo CRM
    while (fread(&medico, sizeof(Medico), 1, arquivo_ivo) == 1) {

        if (medico.CRM == crm) {

            encontrado = 1;

            printf("\nMedico encontrado!\n");

            printf("\nDigite o novo nome: ");
            fgets(medico.nome, sizeof(medico.nome), stdin);
            medico.nome[strcspn(medico.nome, "\n")] = '\0';

            printf("Digite a nova data de nascimento (dd mm aaaa): ");
            scanf("%d %d %d",
                &medico.data_nascimento.dia,
                &medico.data_nascimento.mes,
                &medico.data_nascimento.ano);
            getchar();

            printf("Digite a nova especialidade: ");
            fgets(medico.especialidade, sizeof(medico.especialidade), stdin);
            medico.especialidade[strcspn(medico.especialidade, "\n")] = '\0';

            printf("Digite o novo telefone: ");
            fgets(medico.telefone, sizeof(medico.telefone), stdin);
            medico.telefone[strcspn(medico.telefone, "\n")] = '\0';

            // Retorna ao início do registro encontrado
            fseek(arquivo_ivo, -(long)sizeof(Medico), SEEK_CUR);

            // Atualiza o registro
            fwrite(&medico, sizeof(Medico), 1, arquivo_ivo);

            printf("\nMedico atualizado com sucesso!\n");

            break;
        }
    }

    if (!encontrado) {
        printf("\nMedico nao encontrado!\n");
    }

    fclose(arquivo_ivo);
}

int validarCRM(int crm, const char *caminhoArquivo) {

    FILE *arquivo;
    Medico medico;

    // Verifica se o CRM é positivo
    if (crm <= 0) {
        return 0;
    }

    arquivo = fopen(caminhoArquivo, "rb");

    if (arquivo == NULL) {
        return -1;
    }

    // Percorre os registros procurando o CRM
    while (fread(&medico, sizeof(Medico), 1, arquivo) == 1) {

        if (medico.CRM == crm) {
            fclose(arquivo);
            return 0;
        }
    }

    fclose(arquivo);

    return 1;
}