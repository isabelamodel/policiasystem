#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viatura_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencia_t *ocorrencias);

no_viatura_t *novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *novo_no_ocorrencia(ocorrencia_t ocorrencia);

viatura_t criar_nova_viatura(controle_lista_viatura_t *lista);
ocorrencia_t criar_nova_ocorrencia(controle_lista_ocorrencia_t *lista);

void inserir_no_viatura_lista(controle_lista_viatura_t *aux, no_viatura_t *no_viatura);
void inserir_no_ocorrencia_lista(controle_lista_ocorrencia_t *aux, no_ocorrencia_t *no_ocorrencia);

#endif