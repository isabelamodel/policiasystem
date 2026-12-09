#include "../include/listas.h"
#include "../include/verificacoes.h"
#include "../include/utils.h"
#include "../include/consultas.h"
#include <stdlib.h> 
#include <stdio.h>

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

viatura_t criar_nova_viatura(no_viatura_t *lista)
{
    viatura_t viatura;
    no_viatura_t *id;

    printf("--> INCLUSÃO DE VIATURA <--\n");
    
    do {
        printf("ID da viatura............: ");
        scanf("%i", &viatura.id);
        getchar();

        id = localizar_viaturas_id_recursiva(lista, viatura.id);

        if (id) printf("ID já cadastrado, digite outro.\n");

    } while (id);

    printf("Tipo (carro ou moto).....: ");
    fgets(viatura.tipo, T_STR, stdin);
    retirar_enter(viatura.tipo);
    tornar_maiuscula(viatura.tipo);

    printf("Fabricante...............: ");
    fgets(viatura.fabricante, T_STR, stdin);
    retirar_enter(viatura.fabricante);
    tornar_maiuscula(viatura.fabricante);

    printf("Modelo...................: ");
    fgets(viatura.modelo, T_STR, stdin);
    retirar_enter(viatura.modelo);
    tornar_maiuscula(viatura.modelo);

    printf("Ano de fabricação........: ");
    scanf("%i", &viatura.ano_fabricacao);

    printf("Valor de aquisição.......: ");
    scanf("%f", &viatura.valor_aquisicao);
    getchar();

    //Define a viatura como ativa
    viatura.status = 1;

    printf("Viatura cadastrada com sucesso!\n");

    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(no_ocorrencia_t *lista)
{
    no_ocorrencia_t *id;
    ocorrencia_t ocorrencia;
    int data;

    printf("--> INCLUSÃO DE OCORRÊNCIA <--\n");
    do {
        printf("ID da ocorrência..........: ");
        scanf("%i", &ocorrencia.id);
        getchar();
        id = localizar_ocorrencias_id_recursiva(lista, ocorrencia.id);

        if (id) printf("ID já cadastrado, digite outro.\n");
            
    } while (id);

    printf("Tipo (Assalto, Latrocínio, "
            "Roubo, Furto, Acidente de trânsito, "
            "Outro): ");
    fgets(ocorrencia.tipo, T_STR, stdin);
    retirar_enter(ocorrencia.tipo);
    tornar_maiuscula(ocorrencia.tipo);

    do {
        printf("Digite a data (DD/MM/AAAA)..: ");
        scanf("%d/%d/%d", &ocorrencia.data.dia, &ocorrencia.data.mes, &ocorrencia.data.ano);
        getchar();
        data = verificacao_data(ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
        if (!data) printf("Data inválida! Digite novamente.\n");

    } while (!data);

    printf("Autor da ocorrência.............: ");
    fgets(ocorrencia.autor, T_STR, stdin);
    retirar_enter(ocorrencia.autor);
    tornar_maiuscula(ocorrencia.autor);

    //Define a ocorrência como pendente
    ocorrencia.status = 1;

    printf("Ocorrência cadastrada com sucesso!\n");    

    return ocorrencia;
}

void inserir_no_viatura_lista(controle_lista_viatura_t *aux, no_viatura_t *no_viatura)
{
    if (!aux->primeiro && !aux->ultimo) {
        aux->primeiro = aux->ultimo = no_viatura;
    }
    else {
        aux->ultimo->prox = no_viatura; //coloca o novo nó após o antigo ultimo
        aux->ultimo = no_viatura; // faz com que o ponteiro ultimo aponte para o ultimo nó inserido
    }
}

void inserir_no_ocorrencia_lista(controle_lista_ocorrencia_t *aux, no_ocorrencia_t *no_ocorrencia)
{
     if (!aux->primeiro && !aux->ultimo) { //verifica se a lista está vazia
        aux->primeiro = aux->ultimo = no_ocorrencia; //se está vazia, insere o novo nó e faz com que os ponteiros primeiro e ultimo apontem para ele.
    }
    else { //caso a lista já tenha nós
        aux->ultimo->prox = no_ocorrencia; //coloca o novo nó após o antigo ultimo
        aux->ultimo = no_ocorrencia; // faz com que o ponteiro ultimo aponte para o ultimo nó inserido
    }
}