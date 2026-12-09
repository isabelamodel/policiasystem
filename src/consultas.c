#include "../include/consultas.h"
#include "../include/relatorios.h"
#include "../include/verificacoes.h"
#include <stdio.h>
#include <string.h>

void localizar_ocorrencias_status(no_ocorrencia_t *lista, int status, FILE *saida) 
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.status == status) {
            mostrar_dados_ocorrencia(lista->ocorrencia, saida);
        }
    }
    
} 

void localizar_ocorrencias_tipo(no_ocorrencia_t *lista, char *tipo, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(lista->ocorrencia.tipo, tipo)) {
            mostrar_dados_ocorrencia(lista->ocorrencia, saida);
        }
    }
}

void localizar_ocorrencias_tipo_atendidas(no_ocorrencia_t *lista, char *tipo, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(lista->ocorrencia.tipo, tipo)) {
            if (lista->ocorrencia.status == 0) {
                mostrar_dados_ocorrencia(lista->ocorrencia, saida);
            }
        }
    }
}

void localizar_ocorrencias_por_viatura(no_ocorrencia_t *lista, int id_viatura, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.viatura_utilizada == id_viatura ) {
            mostrar_dados_ocorrencia(lista->ocorrencia, saida);
        }
    }
}

no_ocorrencia_t *localizar_ocorrencias_id_recursiva(no_ocorrencia_t *lista, int id)
{
    if (!lista) return NULL;

    if (lista->ocorrencia.id == id) return lista;

    return localizar_ocorrencias_id_recursiva(lista->prox, id);
}

void localizar_ocorrencias_data(no_ocorrencia_t *lista, data_t inicial, data_t final, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if(verificacao_ocorrencia_intervalo_data(lista->ocorrencia, inicial, final)) {
            mostrar_dados_ocorrencia(lista->ocorrencia, saida);
        }
    }
}

void localizar_viaturas_modelo(controle_lista_viatura_t *lista, char *modelo, FILE *saida)
{
    no_viatura_t *aux = lista->primeiro;
   
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Fabricante;Modelo;Ano de fabricação;Valor aquisição;Status\n");
    }

    for (aux; aux != NULL; aux = aux->prox) {
        if (!strcmp(aux->viatura.modelo, modelo)) {
            mostrar_dados_viatura(aux->viatura, saida);
        }
    }

}

no_viatura_t *localizar_viaturas_id_recursiva(no_viatura_t *lista, int id)
{
    if (!lista) return NULL;

    if (lista->viatura.id == id) return lista;

    return localizar_viaturas_id_recursiva(lista->prox, id);
}

void localizar_viaturas_ativas(no_viatura_t *lista, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Fabricante;Modelo;Ano de fabricação;Valor aquisição;Status\n");
    }

    for (lista; lista != NULL; lista = lista->prox) {
        if (lista->viatura.status == 1) {
            mostrar_dados_viatura(lista->viatura, saida);
        }
    }
}