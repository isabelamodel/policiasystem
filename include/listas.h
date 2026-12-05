#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viatura_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencia_t *ocorrencias);

no_viatura_t *novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *novo_no_ocorrencia(ocorrencia_t ocorrencia);


#endif