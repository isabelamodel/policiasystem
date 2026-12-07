#include "../include/arquivos.h"
#include "../include/relatorios.h"
#include "../include/config.h"
#include "../include/listas.h"
#include <stdio.h>


void escrever_dados_viaturas(no_viatura_t *viatura)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURAS, "wb");

    if (!fp) return;

    while (viatura) {  //fwrite(endereço_de_origem, tamanho_de_cada_item, quantidade_de_itens, arquivo);
        fwrite(&viatura->viatura, sizeof(viatura_t), 1, fp);
        viatura = viatura->prox;
    }

    fclose(fp);
}

void escrever_dados_ocorrencias(no_ocorrencia_t *ocorrencia)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIAS, "wb");

    if (!fp) return; //se fp for nulo, sai da função

    while (ocorrencia) {
    fwrite(&ocorrencia->ocorrencia, sizeof(ocorrencia_t), 1, fp);
    ocorrencia = ocorrencia->prox;
    }

    fclose(fp);
}

void ler_dados_viaturas(controle_lista_viatura_t *controle)
{
    viatura_t viatura_temp; //deixara de existir ao final da execução da função, sairá da pilha
    no_viatura_t *no_viatura = NULL;
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURAS, "rb");

    if (!fp) return;

    //Leitura em si do arquivo binario//Cópia do que foi salvo para nóvas variáveis
    while(!feof(fp)) {
        fread(&viatura_temp, sizeof(viatura_t), 1, fp);
        if (!feof(fp)){
            no_viatura = novo_no_viatura(viatura_temp);
            inserir_no_viatura_lista(controle, no_viatura);
        }
    }

    fclose(fp);
}

void ler_dados_ocorrencias(controle_lista_ocorrencia_t *controle)
{
    ocorrencia_t ocorrencia_temp;
    no_ocorrencia_t *no_ocorrencia = NULL; //é ponteiro pois o malloc devolve um endereço que precisa ser salvo em um ponteiro, ao alocar espaço na memória
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIAS, "rb");

    if (!fp) return;

    while (!feof(fp)) {
        fread(&ocorrencia_temp, sizeof(ocorrencia_t), 1, fp);
        if (!feof(fp)) {
            no_ocorrencia = novo_no_ocorrencia(ocorrencia_temp);
            inserir_no_ocorrencia_lista(controle, no_ocorrencia);
        }
    }

    fclose(fp);
}

void exportar_dados_viaturas_csv(no_viatura_t *no_viatura)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID; Tipo; Fabricante; Modelo; Ano de fabricação; Valor aquisição; Status\n");

    while (no_viatura) {
        fprintf(fp, "%i;", no_viatura->viatura.id);
        fprintf(fp, "%s;", no_viatura->viatura.tipo);
        fprintf(fp, "%s;", no_viatura->viatura.fabricante);
        fprintf(fp, "%s;", no_viatura->viatura.modelo);
        fprintf(fp, "%i;", no_viatura->viatura.ano_fabricacao);
        fprintf(fp, "%.2f;", no_viatura->viatura.valor_aquisicao);
        fprintf(fp, "%s;", no_viatura->viatura.status == 1 ? "ATIVA" : "BAIXADA");

        no_viatura = no_viatura->prox;
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_csv(no_ocorrencia_t *no_ocorrencia)
{
    FILE *fp = NULL;
    
    fp = fopen(OCORRENCIAS_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID; Tipo; Data; Autor; Status; Viatura\n");

    while (no_ocorrencia) {
        fprintf(fp, "%i;", no_ocorrencia->ocorrencia.id);
        fprintf(fp, "%s;", no_ocorrencia->ocorrencia.tipo);
        fprintf(fp, "%02d/%02d/%04d;", no_ocorrencia->ocorrencia.data.dia, no_ocorrencia->ocorrencia.data.mes, no_ocorrencia->ocorrencia.data.ano);
        fprintf(fp, "%s;", no_ocorrencia->ocorrencia.autor);
        fprintf(fp, "%s;", no_ocorrencia->ocorrencia.status == 1 ? "PENDENTE" : "ATENDIDA");
        if (no_ocorrencia->ocorrencia.status == 0) {
            fprintf(fp, "%i;", no_ocorrencia->ocorrencia.viatura_utilizada);
        }
        else {
            fprintf(fp, "-");
        }
            

        no_ocorrencia = no_ocorrencia->prox;
    }

    fclose(fp);
}

void exportar_dados_viaturas_txt(no_viatura_t *no_viatura)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_TXT, "w");

    if (!fp) return;

    while (no_viatura) {
        mostrar_dados_viatura(no_viatura->viatura, fp);
        no_viatura = no_viatura->prox;   //no_viatura percorre os nós
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_txt(no_ocorrencia_t *no_ocorrencia)
{
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_TXT, "w");

    if (!fp) return;

    while (no_ocorrencia) {
        mostrar_dados_ocorrencia(no_ocorrencia->ocorrencia, fp);
        no_ocorrencia = no_ocorrencia->prox; //passa para o proximo nó
    }

    fclose(fp);
}

void exportar_dados_viaturas_html(no_viatura_t *no_viatura)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Fabricante</th>");
    fprintf(fp, "<th>Modelo</th>");
    fprintf(fp, "<th>Ano fabricação</th>");
    fprintf(fp, "<th>Valor aquisição</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (no_viatura) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", no_viatura->viatura.id);
        fprintf(fp, "<td>%s</td>", no_viatura->viatura.tipo);
        fprintf(fp, "<td>%s</td>", no_viatura->viatura.fabricante);
        fprintf(fp, "<td>%s</td>", no_viatura->viatura.modelo);
        fprintf(fp, "<td>%i</td>", no_viatura->viatura.ano_fabricacao);
        fprintf(fp, "<td>%.2f</td>", no_viatura->viatura.valor_aquisicao);
        fprintf(fp, "<td>%s</td>", no_viatura->viatura.status == 1 ? "ATIVA" : "BAIXADA");


        fprintf(fp, "</tr>\n");

        no_viatura = no_viatura->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}

void exportar_dados_ocorrencias_html(no_ocorrencia_t *no_ocorrencia)
{
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data</th>");
    fprintf(fp, "<th>Autor</th>");
    fprintf(fp, "<th>Status</th>");
    if (no_ocorrencia->ocorrencia.status == 0) {
        fprintf(fp, "<th>Viatura utilizada</th>");
    }
    
    
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (no_ocorrencia) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", no_ocorrencia->ocorrencia.id);
        fprintf(fp, "<td>%s</td>", no_ocorrencia->ocorrencia.tipo);
        fprintf(fp, "<td>%02d/%02d/%04d</td>", no_ocorrencia->ocorrencia.data.dia, no_ocorrencia->ocorrencia.data.mes, no_ocorrencia->ocorrencia.data.ano);
        fprintf(fp, "<td>%s</td>", no_ocorrencia->ocorrencia.autor);
        fprintf(fp, "<td>%s</td>", no_ocorrencia->ocorrencia.status == 1 ? "PENDENTE" : "ATENDIDA");
        if (no_ocorrencia->ocorrencia.status == 0) {
            fprintf(fp, "<td>%i</td>", no_ocorrencia->ocorrencia.viatura_utilizada);
        }
        
        fprintf(fp, "</tr>\n");

        no_ocorrencia = no_ocorrencia->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

}
