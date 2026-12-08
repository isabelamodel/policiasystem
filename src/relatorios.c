#include "../include/relatorios.h"
#include "../include/menus.h"
#include "../include/utils.h"
#include <string.h>



void mostrar_dados_viatura(viatura_t viatura, FILE *fp)
{

    if (fp == stdout) {
    fprintf(fp, "ID.................: %i\n", viatura.id);
    fprintf(fp, "Tipo...............: %s\n", viatura.tipo);
    fprintf(fp, "Fabricante.........: %s\n", viatura.fabricante);
    fprintf(fp, "Modelo.............: %s\n", viatura.modelo);
    fprintf(fp, "Ano fabricação.....: %i\n", viatura.ano_fabricacao);
    fprintf(fp, "Valor aquisição....: %.2f\n", viatura.valor_aquisicao);
    fprintf(fp, "Status.............: %s\n", viatura.status == 1 ? "ATIVA" : "BAIXADA");
    fprintf(fp, "\n");
    }
    else {
        fprintf(fp, "%i;%s;%s;%s;%i;%.2f;%s\n",
                viatura.id, viatura.tipo, viatura.fabricante, viatura.modelo,
                viatura.ano_fabricacao, viatura.valor_aquisicao,
                viatura.status == 1 ? "ATIVA" : "BAIXADA");
    }
    
}

void mostrar_dados_ocorrencia(ocorrencia_t ocorrencia, FILE *fp)
{
    if (fp == stdout) {
        fprintf(fp, "ID.................: %i\n", ocorrencia.id);
        fprintf(fp, "Tipo...............: %s\n", ocorrencia.tipo);
        fprintf(fp, "Data...............: %02d/%02d/%04d\n", ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
        fprintf(fp, "Autor..............: %s\n", ocorrencia.autor);
        fprintf(fp, "Status.............: %s\n", ocorrencia.status == 1 ? "PENDENTE" : "ATENDIDA");
        if (ocorrencia.status == 0) {
            fprintf(fp, "Viatura utilizada....: %i\n", ocorrencia.viatura_utilizada);
        }
        fprintf(fp, "\n");
    }
   
    else {
        fprintf(fp, "%i;%s;%02d/%02d/%04d;%s;%s;",
                ocorrencia.id, ocorrencia.tipo, ocorrencia.data.dia, ocorrencia.data.mes, 
                ocorrencia.data.ano, ocorrencia.autor,
                ocorrencia.status == 1 ? "PENDENTE" : "ATENDIDA");

        if (ocorrencia.status == 0) fprintf(fp, "%i", ocorrencia.viatura_utilizada);

        else {
            fprintf(fp, "-");
        }
        fprintf(fp, "\n");
    }
    
}

void listar_viaturas(no_viatura_t *lista, FILE *saida)
{
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Fabricante;Modelo;Ano de fabricação;Valor aquisição;Status\n");
    }
 
    while (lista) {
        mostrar_dados_viatura(lista->viatura, saida);
        lista = lista->prox;
    }
    
}

void listar_ocorrencias(no_ocorrencia_t *lista, FILE *saida)
{
   
    if (saida != stdout) {
        fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
    }


    while (lista) { //enquanto lista aponta para um endereço válido, ou seja, diferente de null
        mostrar_dados_ocorrencia(lista->ocorrencia, saida);
        lista = lista->prox;
    }
    
}

FILE *escolher_saida() 
{
    string nome_arq, destino;
    FILE *fp;
    int opcao;

    opcao = menu_saida_dados();

    if (opcao == 1) return stdout;

    if (opcao == 2) {
        printf("Digite o nome do arquivo a ser gerado: ");
        fgets(nome_arq, T_STR, stdin);
        retirar_enter(nome_arq);

        strcpy(destino, "./relatorios_usuario/");
        strcat(destino, nome_arq);
        strcat(destino, ".csv");

        fp = fopen(destino, "w");

        if (!fp) {
            printf("Não foi possível gerar o arquivo\n");
            return NULL;
        }
    }

    return fp;

}