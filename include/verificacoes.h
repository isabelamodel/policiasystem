#ifndef VERIFICACOES_H
#define VERIFICACOES_H

#include "tipos.h"

int verificacao_id_repetido_viatura(controle_lista_viatura_t *lista, int id);
int verificacao_id_repetido_ocorrencia(controle_lista_ocorrencia_t *lista, int id);
int verificao_data(int dia, int mes, int ano);
int verificacao_ocorrencia_atrelada(controle_lista_ocorrencia_t *lista, int id);


#endif