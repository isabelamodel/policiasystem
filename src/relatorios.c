#include "../include/relatorios.h"


void mostrar_dados_viatura(viatura_t viatura, FILE *fp)
{
    fprintf(fp, "ID.................: %hhu\n", viatura.id);
    fprintf(fp, "Tipo...............: %s\n", viatura.tipo);
    fprintf(fp, "Fabricante.........: %s\n", viatura.fabricante);
    fprintf(fp, "Modelo.............: %s\n", viatura.modelo);
    fprintf(fp, "Ano fabricação.....: %i\n", viatura.ano_fabricacao);
    fprintf(fp, "Valor aquisição....: %.2f\n", viatura.valor_aquisicao);
    fprintf(fp, "Status.............: %s\n", viatura.status == 1 ? "ATIVA" : "BAIXADA");
    printf("\n");

}

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp)
{
    fprintf(fp, "ID.................: %hhu\n", ocorrencia.id);
    fprintf(fp, "Tipo...............: %s\n", ocorrencia.tipo);
    fprintf(fp, "Data...............: %02d/%02d/%04d\n", ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    fprintf(fp, "Autor..............: %s\n", ocorrencia.autor);
    fprintf(fp, "Status.............: %s\n", ocorrencia.status == 1 ? "PENDENTE" : "ATENDIDA");
    if (ocorrencia.status == 0) {
        fprintf(fp, "Viatura utilizada....: %i\n", ocorrencia.viatura_utilizada);
    }
    printf("\n");
    
       
}

void listar_viaturas(no_viatura_t *lista)
{
    if (!lista) printf("Nenhuma viatura cadastrada!\n");

    else {
        while (lista) {
            mostrar_dados_viatura(lista->viatura, stdout);
            lista = lista->prox;
        }
    }
}

void listar_ocorrencias(no_ocorrencia_t *lista)
{
    if (!lista) printf("Nenhuma ocorrência cadastrada!\n");

    else {
        while (lista) { //enquanto lista aponta para um endereço válido, ou seja, diferente de null
            mostrar_dados_ocorrencia(lista->ocorrencia, stdout);
            lista = lista->prox;
        }
    } 
}