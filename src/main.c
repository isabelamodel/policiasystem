#include "../include/tipos.h"
#include "../include/menus.h"
#include "../include/utils.h"
#include "../include/verificacoes.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/consultas.h"
#include "../include/arquivos.h"
#include "../include/operacoes.h"

int main()
{
    controle_lista_viatura_t lista_viaturas;
    controle_lista_ocorrencia_t lista_ocorrencias;

    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

    //Variáveis das opções dos menus
    int opc_menu_princ, opc_menu_viat, opc_menu_atend, opc_menu_oc, opc_menu_export;

    string modelo, tipo;
    int id;
    FILE *saida;
    no_viatura_t *no_viatura;
    no_ocorrencia_t *no_ocorrencia;
    data_t data_inicial, data_final;

    ler_dados_viaturas(&lista_viaturas);
    ler_dados_ocorrencias(&lista_ocorrencias);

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
                            inserir_no_viatura_lista(&lista_viaturas, novo_no_viatura(criar_nova_viatura(lista_viaturas.primeiro)));
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;
                    
                    case 2: //listar todas viaturas
                            limpar_tela();
                            if (!lista_viaturas.primeiro) {
                                printf("Nenhuma viatura cadastrada!\n");
                            }
                            else {
                                saida = escolher_saida();
                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }
                                        listar_viaturas(lista_viaturas.primeiro, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 3: //listar viaturas ativas
                            limpar_tela();
                            if (!verificacao_viatura_ativa(lista_viaturas.primeiro)) {
                                printf("Não há viaturas ativas cadastradas!\n");
                            }
                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_viaturas_ativas(lista_viaturas.primeiro, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            
                            mostrar_mensagem("Pressione ENTER para continuar");    
                            break;

                    case 4: //listar viaturas por modelo
                            limpar_tela();
                            printf ("Digite o modelo a ser consultado: ");
                            fgets(modelo, T_STR, stdin);
                            retirar_enter(modelo);
                            tornar_maiuscula(modelo);
                            if (!verificacao_viatura_modelo(lista_viaturas.primeiro, modelo)) {
                                printf("Nenhuma viatura com modelo '%s' cadastrada!\n", modelo);
                            }
                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }
                                        
                                        localizar_viaturas_modelo(&lista_viaturas, modelo, saida);
                                        fechar_arquivo(saida);
                                }       
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");  
                            break;

                    case 5: //dar baixa em uma viatura
                            limpar_tela();    
                            printf("Digite o ID da viatura a ser baixada: ");
                            scanf("%i", &id);
                            getchar();
                            no_viatura = localizar_viaturas_id_recursiva(lista_viaturas.primeiro, id);
                            if (!no_viatura) printf("Nenhuma viatura com o ID '%i' cadastrada!\n", id);
                            else if (no_viatura->viatura.status == 0) printf("Viatura '%i' já está baixada!\n", id);
                            else {
                                no_viatura->viatura.status = 0;
                                printf("Viatura '%i' baixada com sucesso!", id);
                            }   
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 6: //consultar viatura pelo id
                            limpar_tela();
                            printf("Digite o ID a ser consultado: ");
                            scanf("%i", &id);
                            getchar();
                            no_viatura = localizar_viaturas_id_recursiva(lista_viaturas.primeiro, id);
                            if (!no_viatura) printf("Nenhuma viatura com o ID '%i' cadastrada!\n", id);
                            else {
                                saida = escolher_saida();
                                
                                if (saida) {
                                        if (saida != stdout) {
                                                fprintf(saida, "ID;Tipo;Fabricante;Modelo;Ano de fabricação;Valor aquisição;Status\n");   
                                                printf("Arquivo gerado com sucesso!\n"); 
                                        }

                                        mostrar_dados_viatura(no_viatura->viatura, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");                           
                            break;

                    case 7: //exportar dados
                            do {
                                limpar_tela();
                                opc_menu_export = menu_exportacao_dados();

                                switch (opc_menu_export) {

                                        case 1: //csv
                                                limpar_tela();
                                                if (!lista_viaturas.primeiro) printf("Nenhuma viatura cadastrada!\n");

                                                else {
                                                        exportar_dados_viaturas_csv(lista_viaturas.primeiro);
                                                        printf("Dados exportados com sucesso!\n");
                                                }
                                                
                                                mostrar_mensagem("Pressione ENTER para continuar");
                                                break;

                                        case 2: //html
                                                limpar_tela();
                                                if (!lista_viaturas.primeiro) printf("Nenhuma viatura cadastrada!\n");

                                                else {
                                                        exportar_dados_viaturas_html(lista_viaturas.primeiro);
                                                        printf("Dados exportados com sucesso!\n");
                                                }
                                                
                                                mostrar_mensagem("Pressione ENTER para continuar");
                                                break;
                                }

                            } while (opc_menu_export != 0);

                            break;        

                    case 8: //excluir viatura
                            limpar_tela();
                            printf("Digite o ID da viatura a ser excluída: ");
                            scanf("%i", &id);
                            getchar();
                            no_viatura = localizar_viaturas_id_recursiva(lista_viaturas.primeiro, id);
                            if (!no_viatura) printf("Nenhuma viatura com o ID '%i' encontrada!\n", id);
                            else if (verificacao_ocorrencia_atrelada(&lista_ocorrencias, id)){
                                printf("Não é possivel excluir a viatura.\n");
                                printf("Há ocorrência(s) atrelada(s) à viatura.\n");
                            }
                            else {
                                excluir_no_viatura(&lista_viaturas, no_viatura);
                                printf("Viatura '%i' excluída com sucesso!\n", id);
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");                           
                            break;        
                }

            } while (opc_menu_viat != 0);

            break;

            case 2: do {

                limpar_tela();

                opc_menu_oc = menu_ocorrencias();

                switch(opc_menu_oc) {

                    case 1: //cadastrar ocorrencia
                            limpar_tela();
                            inserir_no_ocorrencia_lista(&lista_ocorrencias, novo_no_ocorrencia(criar_nova_ocorrencia(lista_ocorrencias.primeiro)));    
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 2: // listar todas ocorrencias
                            limpar_tela();
                            if (!lista_ocorrencias.primeiro) {
                                printf("Nenhuma ocorrência cadastrada!\n");
                            }

                            else {
                                saida = escolher_saida();
                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        listar_ocorrencias(lista_ocorrencias.primeiro, saida);
                                        fechar_arquivo(saida);
                                }
                            }

                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 3: // listar ocorrencias atendidas
                            limpar_tela();
                            if (!verificacao_status_ocorrencia(lista_ocorrencias.primeiro, 0)) {
                                printf("Não há ocorrências atendidas!\n");
                            }
                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_status(lista_ocorrencias.primeiro, 0, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;
                    
                    case 4: //listar ocorrencias pendentes
                            limpar_tela();
                            if (!verificacao_status_ocorrencia(lista_ocorrencias.primeiro, 1)) {
                                printf("Não há ocorrências pendentes!\n");
                            }
                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_status(lista_ocorrencias.primeiro, 1, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 5: //consultar ocorrencia por id
                            limpar_tela();
                            printf("Digite o ID a ser consultado: ");
                            scanf("%i", &id);
                            getchar();
                            no_ocorrencia = localizar_ocorrencias_id_recursiva(lista_ocorrencias.primeiro, id);
                            if (!no_ocorrencia) printf("Nenhuma ocorrência com o ID '%i' cadastrada!\n", id);
                            else {
                                saida = escolher_saida();
                                if (saida) {
                                        if (saida != stdout) {
                                                fprintf(saida, "ID;Tipo;Data;Autor;Status;Viatura utilizada\n");
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        mostrar_dados_ocorrencia(no_ocorrencia->ocorrencia, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 6: //consultar ocorrencia por tipo
                            limpar_tela();
                            printf("Digite o tipo de ocorrencia a ser consultado\n");
                            printf("(Assalto, Latrocínio, Roubo, Furto, Acidente de trânsito, Outro): ");
                            fgets(tipo, T_STR, stdin);
                            retirar_enter(tipo);
                            tornar_maiuscula(tipo);
                            if (!verificacao_tipo_ocorrencia(lista_ocorrencias.primeiro, tipo)) {
                                printf("Nenhuma ocorrência do tipo '%s' cadastrada!\n", tipo);
                            }
                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_tipo(lista_ocorrencias.primeiro, tipo, saida);
                                        fechar_arquivo(saida);
                                }        
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");

                            break;

                    case 7: //exportar dados
                            do {
                                limpar_tela();
                                opc_menu_export = menu_exportacao_dados();

                                switch (opc_menu_export) {

                                        case 1: //csv
                                                limpar_tela();
                                                if (!lista_ocorrencias.primeiro) printf("Nenhuma ocorrência cadastrada!\n");

                                                else {
                                                        exportar_dados_ocorrencias_csv(lista_ocorrencias.primeiro);
                                                        printf("Dados exportados com sucesso!\n");
                                                }
                                                
                                                mostrar_mensagem("Pressione ENTER para continuar");
                                                break;

                                        case 2: //html
                                                limpar_tela();
                                                if (!lista_ocorrencias.primeiro) printf("Nenhuma ocorrência cadastrada!\n");

                                                else {
                                                        exportar_dados_ocorrencias_html(lista_ocorrencias.primeiro);
                                                        printf("Dados exportados com sucesso!\n");
                                                }

                                                mostrar_mensagem("Pressione ENTER para continuar");
                                                break;

                                }

                            } while (opc_menu_export != 0);

                            break;    

                    case 8: //excluir ocorrencia
                            limpar_tela();
                            printf("Digite o ID da ocorrência que gostaria de excluir: ");
                            scanf("%i", &id);
                            getchar();
                            no_ocorrencia = localizar_ocorrencias_id_recursiva(lista_ocorrencias.primeiro, id);
                            if (!no_ocorrencia) {
                                printf("Nenhuma ocorrência com o ID '%i' cadastrada!\n", id);
                            }
                            else {
                                excluir_no_ocorrencia(&lista_ocorrencias, no_ocorrencia);
                                printf("Ocorrencia '%i' excluida com sucesso!\n", id);
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;        
                }

            } while (opc_menu_oc != 0);

            break;

            case 3: do {

                limpar_tela();

                opc_menu_atend = menu_atendimento();

                switch(opc_menu_atend) {

                    case 1: //atender uma ocorrencia pendente
                            limpar_tela();    
                            printf("Digite o ID da ocorrência a ser atendida: ");
                            scanf("%i", &id);
                            getchar();
                            no_ocorrencia = localizar_ocorrencias_id_recursiva(lista_ocorrencias.primeiro, id);
                            if (!no_ocorrencia) printf("Nenhuma ocorrência com o ID '%i' cadastrada!\n", id);
                            else if (no_ocorrencia->ocorrencia.status == 0) printf("Essa ocorrência já foi atendida!\n");
                            else {
                                printf("Digite o ID da viatura que atendeu essa ocorrência: ");
                                scanf("%i", &id);
                                getchar();
                                no_viatura = localizar_viaturas_id_recursiva(lista_viaturas.primeiro, id);
                                if (!no_viatura) printf("Nenhuma viatura com o ID '%i' cadastrada!\n", id);
                                else if (no_viatura->viatura.status == 0) printf("Não é possivel atender ocorrências com uma viatura baixada!\n");
                                else {
                                        no_ocorrencia->ocorrencia.viatura_utilizada = id;
                                        no_ocorrencia->ocorrencia.status = 0;
                                        printf("Ocorrência atendida com sucesso!\n");
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;

                    case 2: // listar ocorrencias atendidas por uma determinada viatura
                            limpar_tela();
                            printf("Digite o ID da viatura: ");
                            scanf("%i", &id);
                            getchar();
                            no_viatura = localizar_viaturas_id_recursiva(lista_viaturas.primeiro, id);
                            if (!no_viatura) printf("Nenhuma viatura com o ID '%i' cadastrada!\n", id);
                            else if (!verificacao_ocorrencia_atrelada(&lista_ocorrencias, id)) {
                                printf("Nenhuma ocorrência atendida pela viatura de ID '%i'!\n", id);
                             }

                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_por_viatura(lista_ocorrencias.primeiro, id, saida);
                                        fechar_arquivo(saida);
                                }        
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");

                            break;

                    case 3: //listar ocorrencias atendidas por tipo
                            limpar_tela();
                            printf("Digite o tipo de ocorrencia a ser consultado\n");
                            printf("(Assalto, Latrocínio, Roubo, Furto, Acidente de trânsito, Outro): ");
                            fgets(tipo, T_STR, stdin);
                            retirar_enter(tipo);
                            tornar_maiuscula(tipo);
                            if (!verificacao_tipo_ocorrencia(lista_ocorrencias.primeiro, tipo)) {
                                printf("Nenhuma ocorrência do tipo '%s' cadastrada!\n", tipo);
                            }
                            else if(!verificacao_tipo_ocorrencia_atendida(lista_ocorrencias.primeiro, tipo)) {
                                printf("Nenhuma ocorrência do tipo '%s' atendida!\n", tipo);
                            }

                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_tipo_atendidas(lista_ocorrencias.primeiro, tipo, saida);
                                        fechar_arquivo(saida);
                                }        
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");

                            break;

                    case 4: //listar ocorrencias atendidas por intervalo de data
                            limpar_tela();
                            if (!verificacao_leitura_datas(&data_inicial, &data_final)) {
                                printf("Data inválida, a data inicial dever ser menor que a data final.\n");
                            }

                            else if (!verificacao_ocorrencia_atendida_intervalo(lista_ocorrencias.primeiro, data_inicial, data_final)) {
                                printf("Nenhuma ocorrência atendida nesse intervalo de data!\n");
                            }

                            else {
                                saida = escolher_saida();

                                if (saida) {
                                        if (saida != stdout) {
                                                printf("Arquivo gerado com sucesso!\n");
                                        }

                                        localizar_ocorrencias_data(lista_ocorrencias.primeiro, data_inicial, data_final, saida);
                                        fechar_arquivo(saida);
                                }
                            }
                            mostrar_mensagem("Pressione ENTER para continuar");
                            break;
                }

            } while (opc_menu_atend != 0);

            break;

        }

    } while (opc_menu_princ != 0);

    escrever_dados_viaturas(lista_viaturas.primeiro);
    escrever_dados_ocorrencias(lista_ocorrencias.primeiro);

    return 0;
}