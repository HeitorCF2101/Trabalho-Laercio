// Autora: Júlia

#include <string.h>
#include <stdio.h>

#include "include/tipos.h"
#include "include/funcoesListagem.h"

static int registrosAtivos = 0;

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
}

void Listar_especialidade(char especialidade, Medico *medicos)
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
void Listar_ano(int ano, Medico *medicos)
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

/*
void Listar_consultas(char nome_medico[50], Consulta *consultas)
{
    while()
    {
        if(strcmp(consultas->nome_medico, nome_medico)==0)
        {
            printf("Código da consulta: %d; Nome do médico: %s; Nome do paciente %s; Data da consulta: %d/%d/%d; Valor: R$%.2f; Local de realização: %s", consultas.cod_consulta, consultas.nome_medico, consultas.nome_paciente, consultas.data_consulta.dia, consultas.data_consulta.mes, consultas.data_consulta.ano, consultas.valor, consultas.local);
        }
        consultas ++;
    }
}
void Listar_valores(float valor, Consulta *consultas)
{
    while()
    {
        if(consultas.valor == valor)
        {
            printf("Código da consulta: %d; Nome do médico: %s; Nome do paciente %s; Data da consulta: %d/%d/%d; Valor: R$%.2f; Local de realização: %s", consultas.cod_consulta, consultas.nome_medico, consultas.nome_paciente, consultas.data_consulta.dia, consultas.data_consulta.mes, consultas.data_consulta.ano, consultas.valor, consultas.local);
        }
        consultas ++;
    }
}
*/