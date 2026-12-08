#include "../include/verificacoes.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int verificacao_id_repetido_viatura(controle_lista_viatura_t *lista, int id)
{
    no_viatura_t *atual = lista->primeiro;

    while (atual != NULL) {
        if (atual->viatura.id == id) return 1;

        atual = atual->prox;
    }

    return 0;
}

int verificacao_id_repetido_ocorrencia(controle_lista_ocorrencia_t *lista, int id)
{
    no_ocorrencia_t *atual = lista->primeiro;

    while (atual != NULL) {
        if (atual->ocorrencia.id == id) return 1;

        atual = atual->prox;
    }

    return 0;
}

int verificao_data(int dia, int mes, int ano)
{
    int max_dias;

    //Impõe limite para o usuário não digitar dia, mês ou ano inexistente
    if (ano < 1 || mes < 1 || mes > 12 || dia < 1) {
        return 0;
    }
    //Verifica se o ano é bissexto (fevereiro com 29 dias) ou normal (fevereiro com 28 dias)
    if (mes == 2) {
        if (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0)) {
            max_dias = 29;
        }
        else {
            max_dias = 28;
        }
    }
    //Verifica se o usuário não digitou 31 dias para meses com 30 dias
    else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        max_dias = 30;
    }
    else {
        max_dias = 31;
    }

    if (dia > max_dias) {
        return 0;
    }

    return 1;
    //Função devolve 1 quando a data é válida e 0 quando é uma data inválida

}

int verificacao_ocorrencia_atrelada(controle_lista_ocorrencia_t *lista, int id_viatura)
{
    no_ocorrencia_t *aux = NULL;

    for (aux = lista->primeiro; aux != NULL; aux = aux->prox) {
        if(aux->ocorrencia.status == 0 && 
           aux->ocorrencia.viatura_utilizada == id_viatura) return 1;
    }

    return 0;
}

int verificao_viatura_ativa(no_viatura_t *lista)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->viatura.status == 1) return 1;
    }

    return 0;
}

int verificao_viatura_modelo(no_viatura_t *lista, char *modelo)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(lista->viatura.modelo, modelo)) {
            return 1;
        }
    }

    return 0;
}