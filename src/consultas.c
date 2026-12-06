#include "../include/consultas.h"
#include "../include/relatorios.h"
#include <stdio.h>


void localizar_viaturas_ativas(no_viatura_t *lista)
{
    int flag_achou = 0;

    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->viatura.status == 1) {
            flag_achou = 1;
            mostrar_dados_viatura(lista->viatura, stdout);
        }
    }
    if (!flag_achou) printf("Nenhuma viatura ativa cadastrada!\n");
}

void localizar_ocorrencias_status(no_ocorrencia_t *lista, int status) 
{
    int flag_achou = 0;

    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.status == status) {
            flag_achou = 1;
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
        }
    }

    if (!flag_achou) {
        if (status == 0) printf("Nenhuma ocorrência atendida cadastrada!\n");
        else printf("Nenhuma ocorrência pendente cadastrada!\n");
    }
} //OBS: na hora de passar os parâmetros ao chamar a função não utilizar a lista
//Ja que o parâmetro é um nó