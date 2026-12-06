#include "../include/tipos.h"
#include "../include/menus.h"
#include "../include/utils.h"
#include "../include/verificacoes.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/consultas.h"
#include <stdio.h>

int main()
{
    controle_lista_viatura_t lista_viaturas;
    controle_lista_ocorrencia_t lista_ocorrencias;

    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

    //Variáveis das opções dos menus
    int opc_menu_princ, opc_menu_viat, opc_menu_atend, opc_menu_oc;

    do {

        limpar_tela();

        opc_menu_princ = menu_principal();

        switch (opc_menu_princ) {

            case 1: do {

                limpar_tela();
            
                opc_menu_viat = menu_viaturas();

                switch (opc_menu_viat) {

                    case 1: //cadastrar viatura
                            limpar_tela();
                            inserir_no_viatura_lista(&lista_viaturas, novo_no_viatura(criar_nova_viatura(&lista_viaturas)));
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;
                    
                    case 2: //listar todas viaturas
                            limpar_tela();    
                            listar_viaturas(lista_viaturas.primeiro);
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 3: //listar viaturas ativas
                            limpar_tela();    
                            localizar_viaturas_ativas(lista_viaturas.primeiro);
                            mostrar_mensagem("Pressione ENTER para continuar");    
                            break;

                    case 4: //listar viaturas por modelo
                            break;

                    case 5: //dar baixa em uma viatura
                            break;

                    case 6: //consultar viatura pelo id
                            break;
                }

            } while (opc_menu_viat != 0);

            break;

            case 2: do {

                limpar_tela();

                opc_menu_oc = menu_ocorrencias();

                switch(opc_menu_oc) {

                    case 1: //cadastrar ocorrencia
                            break;

                    case 2: // listar todas ocorrencias
                            break;

                    case 3: // listar ocorrencias atendidas
                            break;
                    
                    case 4: //listar ocorrencias pendentes
                            break;

                    case 5: //consutar ocorrencia por id
                            break;

                    case 6: //consultar ocorrencia por tipo
                            break;
                }

            } while (opc_menu_oc != 0);

            break;

            case 3: do {

                limpar_tela();

                opc_menu_atend = menu_atendimento();

                switch(opc_menu_atend) {

                    case 1: //atender uma ocorrencia pendente
                            break;

                    case 2: // listar ocorrencias atendidas por uma determinada viatura
                            break;

                    case 3: //listar ocorrencias atendidas por tipo
                            break;

                    case 4: //listar ocorrencias atendidas por intervalo de data
                            break;
                }

            } while (opc_menu_atend != 0);

            break;

        }

    } while (opc_menu_princ != 0);


    return 0;
}