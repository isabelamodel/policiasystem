#include "../include/menus.h"
#include <stdio.h>

int menu_principal()
{
    int opcao;

    printf("---------------------------------\n");
    printf("PoliciaSystem - (Versão 03.12I02)\n");
    printf("---------------------------------\n");
    printf("1.Viaturas\n");
    printf("2.Ocorrências\n");
    printf("3.Atendimento\n");
    printf("0.Encerrar programa\n");
    printf("Selecione uma opção\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_viaturas()
{
    int opcao;

    printf("------------------------\n");
    printf(">>> MENU DE VIATURAS <<<\n");
    printf("------------------------\n");
    printf("1.Cadastrar viatura\n");
    printf("2.Listar todas as viaturas\n");
    printf("3.Listar viaturas ativas\n");
    printf("4.Listar viaturas por modelo\n");
    printf("5.Dar baixa em uma viatura\n");
    printf("6.Consultar viatura pelo id\n");
    printf("7.Exportar dados\n");
    printf("8.Exluir viatura\n");
    printf("0.Voltar ao menu principal\n");
    printf("Selecione uma opção\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_ocorrencias()
{
    int opcao;

    printf("---------------------------\n");
    printf(">>> MENU DE OCORRÊNCIAS <<<\n");
    printf("---------------------------\n");
    printf("1.Cadastrar ocorrência\n");
    printf("2.Listar todas as ocorrências\n");
    printf("3.Listar ocorrências atendidas\n");
    printf("4.Listar ocorrências pendentes\n");
    printf("5.Consultar ocorrência por id\n");
    printf("6.Consultar ocorrência por tipo\n");
    printf("7.Exportar dados\n");
    printf("8.Excluir ocorrência\n");
    printf("0.Voltar ao menu principal\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_atendimento()
{
    int opcao;

    printf("---------------------------\n");
    printf(">>> MENU DE ATENDIMENTO <<<\n");
    printf("---------------------------\n");
    printf("1.Atender uma ocorrência pendente\n");
    printf("2.Listar ocorrências atendidas por uma determinada viatura\n");
    printf("3.Listar ocorrências atendidas por tipo\n");
    printf("4.Listar ocorrências atendidas por intervalo de data\n");
    printf("0.Voltar ao menu principal\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_exportacao_dados()
{
    int opcao;

    printf("-----------------------------------\n");
    printf(">>> MENU DE EXPORTAÇÃO DE DADOS <<<\n");
    printf("-----------------------------------\n");
    printf("1.Exportar dados para .txt\n");
    printf("2.Exportar dados para .csv\n");
    printf("3.Exportar dados para .html\n");
    printf("0.Voltar ao menu anterior\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;
}

int menu_saida_dados()
{
    int opcao;

    printf("--------------\n");
    printf("SAÍDA DE DADOS\n");
    printf("--------------\n");
    printf("1.Tela\n");
    printf("2.Gerar Arquivo CSV\n");
    printf("::: ");
    scanf("%i", &opcao);
    getchar();

    return opcao;

}