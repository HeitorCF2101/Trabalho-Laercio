// Autora: Júlia

#ifndef TIPOS_H
#define TIPOS_H

typedef struct{
    int dia;
    int mes;
    int ano;
}Data;

typedef struct{
    int CRM;
    char nome[50];
    Data data_nascimento;
    char especialidade[20];
    char telefone[12];
}Medico;

typedef struct{
    int cod_consulta;
    char nome_medico[50];
    char nome_paciente[50];
    Data data_consulta;
    float valor;
    char local[30];
}Consulta;

#endif // TIPOS_H