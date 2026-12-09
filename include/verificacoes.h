#ifndef VERIFICACOES_H
#define VERIFICACOES_H

#include "tipos.h"

int verificacao_data(int dia, int mes, int ano);
int verificacao_leitura_datas(data_t *inicial, data_t *final);

int verificacao_ocorrencia_atrelada(controle_lista_ocorrencia_t *lista, int id);
int verificacao_status_ocorrencia(no_ocorrencia_t *lista, int status);
int verificacao_tipo_ocorrencia(no_ocorrencia_t *lista, char *tipo);
int verificacao_tipo_ocorrencia_atendida(no_ocorrencia_t *lista, char *tipo);
int verificacao_ocorrencia_intervalo_data(ocorrencia_t, data_t inicial, data_t final);
int verificacao_ocorrencia_atendida_intervalo(no_ocorrencia_t *lista, data_t inicial, data_t final);

int verificacao_viatura_ativa(no_viatura_t *lista);
int verificacao_viatura_modelo(no_viatura_t *lista, char *modelo);

#endif