/*
 * lista.h — TAD Lista encadeada para o TP01
 * UCB · Algoritmos e Programação Estruturada · 2026
 *
 * Define a struct Registro (33 campos do CSV), o nó da lista
 * e as operações disponíveis, incluindo as 3 funções do trabalho.
 */

#ifndef LISTA_H
#define LISTA_H

#define MAX_STR    256
#define MAX_CAMPOS  33

/* ----------------------------------------------------------------
 * Registro — representa uma linha do CSV
 * ---------------------------------------------------------------- */
typedef struct {
    char   sigla_tribunal[32];
    char   procedimento[MAX_STR];
    char   ramo_justica[MAX_STR];
    char   sigla_grau[8];
    char   uf_oj[4];
    char   municipio_oj[MAX_STR];
    int    id_ultimo_oj;
    char   nome[MAX_STR];
    char   mesano_cnm1[32];
    char   mesano_sent[32];
    int    casos_novos_2026;
    int    julgados_2026;
    int    prim_sent2026;
    int    suspensos_2026;
    int    dessobrestados_2026;
    double cumprimento_meta1;
    int    distm2_a;
    int    julgm2_a;
    int    suspm2_a;
    double cumprimento_meta2a;
    int    distm2_ant;
    int    julgm2_ant;
    int    suspm2_ant;
    int    desom2_ant;
    double cumprimento_meta2ant;
    int    distm4_a;
    int    julgm4_a;
    int    suspm4_a;
    double cumprimento_meta4a;
    int    distm4_b;
    int    julgm4_b;
    int    suspm4_b;
    double cumprimento_meta4b;
} Registro;

/* ----------------------------------------------------------------
 * Nó da lista encadeada
 * ---------------------------------------------------------------- */
typedef struct No {
    Registro  dado;
    struct No *prox;
} No;

/* ----------------------------------------------------------------
 * Lista encadeada simples
 * ---------------------------------------------------------------- */
typedef struct {
    No  *cabeca;
    int  tamanho;
} Lista;

/* ----------------------------------------------------------------
 * Operações da lista
 * ---------------------------------------------------------------- */
Lista *criarLista(void);
void   inserirFinal(Lista *l, Registro r);
void   destruirLista(Lista *l);

/* ----------------------------------------------------------------
 * Funções do TP01
 * ---------------------------------------------------------------- */

/* 1) Lê todos os CSVs do diretório, carrega na lista e grava
 *    um único arquivo CSV concatenado em <saida>.            */
void concatenarArquivos(Lista *l, const char *diretorio, const char *saida);

/* 2) Percorre a lista, agrupa por sigla_tribunal e grava
 *    resumo das metas em <saida>.                           */
void gerarResumo(Lista *l, const char *saida);

/* 3) Percorre a lista e grava em <municipio>.txt todas as
 *    linhas cujo municipio_oj corresponda ao valor fornecido. */
void filtrarMunicipio(Lista *l, const char *municipio);

#endif /* LISTA_H */
