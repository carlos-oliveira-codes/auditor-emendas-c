/*Servem para evitar que este arquivo seja incluido duas vezes durante a
 * compilacao. Se o compilador ler as mesmas structs duas vezes, ele gera
 * erro de "redefinicao de tipo"*/
#ifndef AUDITOR_H
#define AUDITOR_H

#include <stdio.h>

/* Tamanho maximo de uma linha lida do CSV pelo fgets.
 * Colocamos 4096 bytes porque colunas de descricao (como Nome Plano Orcamentario)
 * sao bem longas e um buffer pequeno cortaria a linha no meio. */
#define MAX_LINHA 4096

/* Tamanho maximo de cada texto. */
#define MAX_NOME 120   /* TAM do Nome do parlamentar/autor */
#define MAX_UF 40      /* TAM do Nome do estado */
#define MAX_COD_AUT 20 /* TAM do Codigo do autor */

/* Capacidade maxima dos arrays fixos
 * Como o CSV reune emendas de varios anos, 4000 posicoes dao folga para todos
 * os parlamentares/comissoes unicos, e 40 posicoes cobrem os 27 estados +
 * categorias especiais (como "Nacional", "Exterior" ou "Sem informacao"). */
#define MAX_AUTORES 4000
#define MAX_UFS 40

/* ============================================================================
 * INDICES DAS COLUNAS DO ARQUIVO EmendasParlamentares.csv
 * ----------------------------------------------------------------------------
 * Mapeia o numero exato de cada coluna que precisamos ler entre as 29 colunas
 * do arquivo real do Portal da Transparencia.
 * ============================================================================ */
#define COL_COD_AUTOR 3  /* Coluna "Codigo do Autor da Emenda" */
#define COL_AUTOR 4      /* Coluna "Nome do Autor da Emenda" */
#define COL_UF 11        /* Coluna "UF" (ex: "SAO PAULO") */
#define COL_EMPENHADO 23 /* Coluna "Valor Empenhado" (dinheiro prometido) */
#define COL_PAGO 25      /* Coluna "Valor Pago" (dinheiro efetivamente entregue) */

/* Structs */
typedef struct
{
    char codAutor[MAX_COD_AUT]; /* Usado para filtrar "S/I" no ranking de autores */
    char autor[MAX_NOME];       /* Nome do autor da emenda */
    char uf[MAX_UF];            /* Estado de destino da emenda */
    double valorEmpenhado;      /* Valor empenhado convertido para numero (double) */
    double valorPago;           /* Valor pago convertido para numero (double) */
} Emenda;

typedef struct
{
    char nome[MAX_NOME];   /* Chave de identificacao do parlamentar */
    int qtdEmendas;        /* Quantas linhas/emendas esse autor possui */
    double totalEmpenhado; /* Soma de todos os valores empenhados dele */
    double totalPago;      /* Soma de todos os valores pagos dele */
} Parlamentar;

/* ResumoUF agrupa o dinheiro por Estado (UF). */
typedef struct
{
    char uf[MAX_UF];       /* Nome do estado (ex: "PERNAMBUCO") */
    int qtdEmendas;        /* Total de emendas destinadas a este estado */
    double totalEmpenhado; /* Soma total empenhada no estado */
    double totalPago;      /* Soma total paga no estado */
} ResumoUF;

#endif