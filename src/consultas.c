#include "../include/consultas.h"
#include "../include/relatorios.h"
#include <stdio.h>
#include <string.h>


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