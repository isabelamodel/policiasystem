#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>
#include <stdint.h>

#define T_STR 100

typedef char string[T_STR];

//Viatura
typedef struct viatura {
    uint8_t id;
    string tipo;
    string fabricante;
    string modelo;
    int ano_fabricacao;
    float valor_aquisicao;
    bool status
} viatura_t;

typedef struct ocorrencia {
    uint8_t id;
    string tipo;
    struct data data;
    string autor;
    int status;
    int viatura_utilizada;

} ocorrencia_t;

typedef struct no_viatura {
    viatura_t viatura
    struct no_viatura *prox

} no_viatura_t;

typedef struct no_ocorrencia {
    ocorrencia_t ocorrencia
    struct no_ocorrencia *prox

} no_ocorrencia_t;


#endif