#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"
#include <stdio.h>

void mostrar_dados_viatura(viatura_t viatura, FILE *fp);
void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp);

void listar_viaturas(no_viatura_t *lista);
void listar_ocorrencias(no_ocorrencia_t *lista);


#endif