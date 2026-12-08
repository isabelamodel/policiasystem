#include "../include/utils.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void limpar_tela() 
{
    system("clear");
}

void tornar_maiuscula(char *str)
{
    for (int i = 0; i < strlen(str); i++) {
        *(str+i) = toupper(*(str+i));
    }
}

void retirar_enter(char *str)
{
    *(str+strlen(str)-1) = '\0';
}

void mostrar_mensagem(char *mensagem)
{
    printf("\n*** %s ***\n", mensagem);
    getchar();
}

void fechar_arquivo(FILE *fp)
{
    if (fp != stdout) fclose(fp);
}