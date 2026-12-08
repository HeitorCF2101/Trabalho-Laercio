#ifndef FILEFUNCTIONS_H
#define FILEFUNCTIONS_H

#include "include/tipos.h"

int escreverRegistro(const char* p_caminhoArquivo, Medico* p_itens, size_t qtd);

int lerRegistrosIndice(const char* p_caminhoArquivo, long p_indice, Medico* p_alvo);

int buscarRegistros(const char* p_arquivo, const char* p_input_buscar);

#endif // FILEFUNCTIONS_H