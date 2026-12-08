#include "../include/operacoes.h"
#include <stdio.h>
#include <stdlib.h>

void excluir_no_viatura(controle_lista_viatura_t *controle, no_viatura_t *no)
{
    no_viatura_t *anterior = NULL;

    if (!no) return;

    if (controle->primeiro == no) {     //remoção do primeiro nó
        controle->primeiro = no->prox;
        if (controle->ultimo == no ) {
            controle->ultimo = NULL;    //era o único nó
        }
    }
    else {                              //nó do meio ou final
        for(anterior = controle->primeiro; anterior->prox != no; anterior = anterior->prox);
        
        anterior->prox = no->prox;

        if(controle->ultimo == no) {       //remoção do último nó
            controle->ultimo = anterior;
        }
    }

    free(no);
}

void excluir_no_ocorrencia(controle_lista_ocorrencia_t *controle, no_ocorrencia_t *no)
{
    no_ocorrencia_t *anterior = NULL;

    if (!no) return;

    if (controle->primeiro == no) {
        controle->primeiro = no->prox;
        if (controle->ultimo == no) {
            controle->ultimo = NULL;
        }
    }

    else {
        for (anterior = controle->primeiro; anterior->prox != no; anterior = anterior->prox);
        
        anterior->prox = no->prox;

        if (controle->ultimo == no) {
            controle->ultimo = anterior;
        }
    }

    free(no);
}
