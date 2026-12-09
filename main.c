#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "include/fileFunction.h"
#include "include/tipos.h"
#include "include/contarRegistrosAtivos.h"
#include "include/funcaoValidarData.h"
#include "include/funcoesArthur.h"

static const char* arquivoTestes = "dados/dadosTeste.bin";
static const char* arquivoDados = "dados/dados.bin";

void menu(){
    const char* title = "\n------------Sistema de Cadastro de Médicos------------\n";
    const char* options = "| 1. criar novo registro | 2. procurar um registro | 3. atualizar registro | 4. gerar relatório |\n";

    int entrada = 10;

    while(entrada != 0){
        system("clear");
        printf("%s", title);
        printf("%s", options);

        scanf("%d", &entrada);

        if(entrada == 1){
            system("clear");
            printf("\nNovo Registro:\n");

            Medico* novoRegistro = (Medico*) malloc(sizeof(Medico));

            printf("\tCRM: ");
            scanf("%d", &novoRegistro->CRM);
            printf("\tNome completo: ");
            scanf(" %50[^\n]", novoRegistro->nome);

            Data data;

            printf("\tData:\n");
            printf("\t\tDia: ");
            scanf("%d", &data.dia);
            printf("\t\tMes: ");
            scanf("%d", &data.mes);
            printf("\t\tAno: ");
            scanf("%d", &data.ano);

            if(Validar_data(data.dia, data.mes, data.ano) == 0){
                novoRegistro->data_nascimento.dia = data.dia;
                novoRegistro->data_nascimento.mes = data.mes;
                novoRegistro->data_nascimento.ano = data.ano;
            }
            else{
                printf("Digite uma data válida: ");
                printf("\t\tDia: ");
                scanf("%d", &data.dia);
                printf("\t\tMes: ");
                scanf("%d", &data.mes);
                printf("\t\tAno: ");
                scanf("%d", &data.ano);
            }

            printf("\tEspecialidade: ");
            scanf(" %20[^\n]", novoRegistro->especialidade);
            printf("\tTelefone: ");
            scanf(" %12[^\n]", novoRegistro->telefone);

            escreverRegistro(arquivoDados, novoRegistro, 1);
        }

        else if(entrada == 2){
            system("clear");
            printf("\nProcurar Registro:\n");

            char nome[50];
            printf("\tNome do médico: ");
            scanf(" %50[^\n]", nome);

            buscarRegistros(arquivoDados, nome);

            scanf("%d", &entrada);
        }

        else if(entrada == 3){
            system("clear");
            printf("\nAtualizar Registro:\n");
            atualizarMedico();
            scanf("%d", &entrada);
        }

        else if(entrada == 4){
            system("clear");
            printf("\nGerar Relatório:\n");
            alfabetica();
            scanf("%d", &entrada);
        }

    }

}

int testes(){

    Medico dados[5];

    dados[0] = (Medico){10001, "Augusto Fernandes Lima", {2, 3, 1982}, "Cardiologista", "38999988880"};
    dados[1] = (Medico){10002, "Maria da Silva", {15, 7, 1975}, "Dermatologista", "38999977770"};
    dados[2] = (Medico){10003, "João Pereira", {30, 11, 1990}, "Pediatra", "38999966660"};
    dados[3] = (Medico){10004, "Ana Souza", {5, 2, 1985}, "Ginecologista", "38999955550"};
    dados[4] = (Medico){10005, "Carlos Oliveira", {20, 9, 1978}, "Ortopedista", "38999944440"};

    if(escreverRegistro(arquivoTestes, dados, 5) != 0){
        return EXIT_FAILURE;
    }

    int qtdRegistrosAtivos = (int)contarRegistrosAtivos(arquivoTestes);

    printf("Registros ativos: %d", qtdRegistrosAtivos);

    return EXIT_SUCCESS;
}

int main(){

    menu();

    return 0;
}
