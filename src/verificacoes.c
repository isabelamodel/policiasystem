#include "../include/verificacoes.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int verificacao_data(int dia, int mes, int ano)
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

int verificacao_leitura_datas(data_t *inicial, data_t* final)
{
    do {
        printf("Digite a data inicial (DD/MM/AAAA): ");
        scanf("%d/%d/%d", &inicial->dia, &inicial->mes, &inicial->ano);
        getchar();
    } while (!verificacao_data(inicial->dia, inicial->mes, inicial->ano));

    do {
        printf("Digite a data final (DD/MM/AAAA): ");
        scanf("%d/%d/%d", &final->dia, &final->mes, &final->ano);
        getchar();
    } while (!verificacao_data(final->dia, final->mes, final->ano));
    
    //Verifica se o usuário não digitou a data inicial maior que a data final
   if (inicial->ano > final->ano || (inicial->ano == final->ano && inicial->mes > final->mes) ||
      (inicial->ano == final->ano && inicial->mes == final->mes && inicial->dia > final->dia)) {
        return 0;
    }

    return 1;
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

int verificacao_status_ocorrencia(no_ocorrencia_t *lista, int status)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.status == status) return 1;
    }

    return 0;
}

int verificacao_tipo_ocorrencia(no_ocorrencia_t *lista, char *tipo)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(lista->ocorrencia.tipo, tipo)) return 1;
    }

    return 0;
}

int verificacao_tipo_ocorrencia_atendida(no_ocorrencia_t *lista, char *tipo)
{
    for (; lista != NULL; lista = lista->prox){
        if (lista->ocorrencia.status == 0 && (!strcmp(lista->ocorrencia.tipo, tipo))) return 1;
        
    }

    return 0;
}

int verificacao_ocorrencia_intervalo_data(ocorrencia_t ocorrencia, data_t inicial, data_t final)
{
    int dia = ocorrencia.data.dia, mes = ocorrencia.data.mes, ano = ocorrencia.data.ano;

    if (ocorrencia.status == 1) return 0;

    //verificando se a data da ocorrencia está no intervalo passado pelo usuário
    if ((ano > inicial.ano || 
        (ano == inicial.ano && mes > inicial.mes) ||
        (ano == inicial.ano && mes == inicial.mes && dia >= inicial.dia)) 
        &&
        (ano < final.ano ||
        (ano == final.ano && mes < final.mes) ||
        (ano == final.ano && mes == final.mes && dia <= final.dia))) {
            return 1;
    }

    return 0;
}

int verificacao_ocorrencia_atendida_intervalo(no_ocorrencia_t *lista, data_t inicial, data_t final)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if(verificacao_ocorrencia_intervalo_data(lista->ocorrencia, inicial, final))
        return 1;
    }
    return 0;
}

int verificacao_viatura_ativa(no_viatura_t *lista)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->viatura.status == 1) return 1;
    }

    return 0;
}

int verificacao_viatura_modelo(no_viatura_t *lista, char *modelo)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(lista->viatura.modelo, modelo)) {
            return 1;
        }
    }

    return 0;
}
