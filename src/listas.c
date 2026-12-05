#include "../include/listas.h"
#include <stdlib.h> 

void inicializar_lista_viaturas(controle_lista_viatura_t *viaturas)
{
    viaturas->primeiro = NULL;
    viaturas->ultimo = NULL;
}

void inicializar_lista_ocorrencias(controle_lista_ocorrencia_t *ocorrencias)
{
    ocorrencias->primeiro = NULL;
    ocorrencias->ultimo = NULL;
}

no_viatura_t *novo_no_viatura(viatura_t viatura)
{
    no_viatura_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_viatura_t));

    novo_no->viatura = viatura;
    novo_no->prox = NULL;

    return novo_no;
}

no_ocorrencia_t *novo_no_ocorrencia(ocorrencia_t ocorrencia)
{
    no_ocorrencia_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_ocorrencia_t));
    
    novo_no->ocorrencia = ocorrencia; //atribuindo o que foi passado no parâmetro ocorrencia para dentro do nó na seção ocorrencia
    novo_no->prox = NULL;

    return novo_no;
}