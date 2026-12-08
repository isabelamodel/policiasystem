#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "tipos.h"
#include <stdio.h>

void localizar_viaturas_ativas(no_viatura_t *lista, FILE *saida);
void localizar_ocorrencias_status(no_ocorrencia_t *lista, int status);

void localizar_viaturas_modelo(controle_lista_viatura_t *lista, char *modelo, FILE *saida);
no_viatura_t *localizar_viaturas_id_recursiva(no_viatura_t *lista, int id);




#endif