#ifndef VERIFICACOES_H
#define VERIFICACOES_H

#include "tipos.h"

int verificao_data(int dia, int mes, int ano);
int verificacao_ocorrencia_atrelada(controle_lista_ocorrencia_t *lista, int id);
int verificacao_viatura_ativa(no_viatura_t *lista);
int verificacao_viatura_modelo(no_viatura_t *lista, char *modelo);
int verificacao_status_ocorrencia(no_ocorrencia_t *lista, int status);
int verificacao_tipo_ocorrencia(no_ocorrencia_t *lista, char *tipo);

#endif