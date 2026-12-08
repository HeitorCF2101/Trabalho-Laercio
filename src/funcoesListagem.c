// Autora: Júlia

#include "include/funcoesListagem.h"

#include "include/contarRegistrosAtivos.h"

#include <string.h>
#include <stdio.h>

void Listar_especialidade(const char* especialidade, Medico *medicos, int registrosAtivos)
{
    int i = 0;
    while(i <= registrosAtivos)
    {
        if(strcmp(medicos->especialidade, especialidade)==0)
        {
            printf("CRM: %d; Nome: %s; Data de nascimento: %d/%d/%d; Especialidade: %s;Telefone: %s\n", medicos->CRM, medicos->nome, medicos->data_nascimento.dia, medicos->data_nascimento.mes, medicos->data_nascimento.ano, medicos->especialidade, medicos->telefone);
        }
        medicos ++;
        i ++;
    }
}

void Listar_ano(int ano, Medico *medicos, int registrosAtivos)
{
    int i = 0;
    while(i <= registrosAtivos)
    {
        if(medicos->data_nascimento.ano == ano)
        {
            printf("CRM: %d; Nome: %s; Data de nascimento: %d/%d/%d; Especialidade: %s;Telefone: %s\n", medicos->CRM, medicos->nome, medicos->data_nascimento.dia, medicos->data_nascimento.mes, medicos->data_nascimento.ano, medicos->especialidade, medicos->telefone);
        }
        medicos ++;
        i ++;
    }
}
