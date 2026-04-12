/*
 * lista.c — Implementação do TAD Lista e das 3 funções do TP01
 * UCB · Algoritmos e Programação Estruturada · 2026
 */

#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

/* ================================================================
 *  OPERAÇÕES DA LISTA
 * ================================================================ */

Lista *criarLista(void) {
    Lista *l = (Lista *)malloc(sizeof(Lista));
    if (!l) { fprintf(stderr, "Erro: sem memoria.\n"); exit(1); }
    l->cabeca  = NULL;
    l->tamanho = 0;
    return l;
}

void inserirFinal(Lista *l, Registro r) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) { fprintf(stderr, "Erro: sem memoria.\n"); exit(1); }
    novo->dado = r;
    novo->prox = NULL;

    if (!l->cabeca) {
        l->cabeca = novo;
    } else {
        No *p = l->cabeca;
        while (p->prox) p = p->prox;
        p->prox = novo;
    }
    l->tamanho++;
}

void destruirLista(Lista *l) {
    No *p = l->cabeca;
    while (p) {
        No *prox = p->prox;
        free(p);
        p = prox;
    }
    free(l);
}

/* ================================================================
 *  HELPERS INTERNOS
 * ================================================================ */

/*
 * parseLinha — extrai os campos de uma linha CSV com suporte a
 * campos entre aspas duplas. Retorna o número de campos lidos.
 */
static int parseLinha(const char *linha, char campos[][MAX_STR], int maxCampos) {
    int n = 0;
    const char *p = linha;

    while (n < maxCampos) {
        char *dest = campos[n];
        int   i    = 0;

        if (*p == '"') {
            p++; /* abre aspas */
            while (*p && *p != '"') {
                if (i < MAX_STR - 1) dest[i++] = *p;
                p++;
            }
            if (*p == '"') p++; /* fecha aspas */
        } else {
            while (*p && *p != ',' && *p != '\n' && *p != '\r') {
                if (i < MAX_STR - 1) dest[i++] = *p;
                p++;
            }
        }
        dest[i] = '\0';
        n++;

        if (*p == ',') { p++; continue; }
        break;
    }
    return n;
}

/*
 * camposParaRegistro — preenche um Registro a partir do array
 * de campos extraído por parseLinha. Retorna 1 em caso de sucesso.
 */
static int camposParaRegistro(char campos[][MAX_STR], int n, Registro *r) {
    if (n < MAX_CAMPOS) return 0;

    strncpy(r->sigla_tribunal,   campos[0],  31);         r->sigla_tribunal[31]  = '\0';
    strncpy(r->procedimento,     campos[1],  MAX_STR - 1); r->procedimento[MAX_STR-1] = '\0';
    strncpy(r->ramo_justica,     campos[2],  MAX_STR - 1); r->ramo_justica[MAX_STR-1] = '\0';
    strncpy(r->sigla_grau,       campos[3],  7);           r->sigla_grau[7]       = '\0';
    strncpy(r->uf_oj,            campos[4],  3);           r->uf_oj[3]            = '\0';
    strncpy(r->municipio_oj,     campos[5],  MAX_STR - 1); r->municipio_oj[MAX_STR-1] = '\0';
    r->id_ultimo_oj              = atoi(campos[6]);
    strncpy(r->nome,             campos[7],  MAX_STR - 1); r->nome[MAX_STR-1]     = '\0';
    strncpy(r->mesano_cnm1,      campos[8],  31);          r->mesano_cnm1[31]     = '\0';
    strncpy(r->mesano_sent,      campos[9],  31);          r->mesano_sent[31]     = '\0';
    r->casos_novos_2026          = atoi(campos[10]);
    r->julgados_2026             = atoi(campos[11]);
    r->prim_sent2026             = atoi(campos[12]);
    r->suspensos_2026            = atoi(campos[13]);
    r->dessobrestados_2026       = atoi(campos[14]);
    r->cumprimento_meta1         = atof(campos[15]);
    r->distm2_a                  = atoi(campos[16]);
    r->julgm2_a                  = atoi(campos[17]);
    r->suspm2_a                  = atoi(campos[18]);
    r->cumprimento_meta2a        = atof(campos[19]);
    r->distm2_ant                = atoi(campos[20]);
    r->julgm2_ant                = atoi(campos[21]);
    r->suspm2_ant                = atoi(campos[22]);
    r->desom2_ant                = atoi(campos[23]);
    r->cumprimento_meta2ant      = atof(campos[24]);
    r->distm4_a                  = atoi(campos[25]);
    r->julgm4_a                  = atoi(campos[26]);
    r->suspm4_a                  = atoi(campos[27]);
    r->cumprimento_meta4a        = atof(campos[28]);
    r->distm4_b                  = atoi(campos[29]);
    r->julgm4_b                  = atoi(campos[30]);
    r->suspm4_b                  = atoi(campos[31]);
    r->cumprimento_meta4b        = atof(campos[32]);
    return 1;
}

/* Escreve um Registro como linha CSV no arquivo de saída */
static void escreverLinha(FILE *f, const Registro *r) {
    fprintf(f,
        "\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",%d,\"%s\","
        "\"%s\",\"%s\",%d,%d,%d,%d,%d,%.2f,"
        "%d,%d,%d,%.2f,%d,%d,%d,%d,%.2f,"
        "%d,%d,%d,%.2f,%d,%d,%d,%.2f\n",
        r->sigla_tribunal, r->procedimento, r->ramo_justica,
        r->sigla_grau, r->uf_oj, r->municipio_oj,
        r->id_ultimo_oj, r->nome,
        r->mesano_cnm1, r->mesano_sent,
        r->casos_novos_2026, r->julgados_2026,
        r->prim_sent2026, r->suspensos_2026, r->dessobrestados_2026,
        r->cumprimento_meta1,
        r->distm2_a, r->julgm2_a, r->suspm2_a, r->cumprimento_meta2a,
        r->distm2_ant, r->julgm2_ant, r->suspm2_ant,
        r->desom2_ant, r->cumprimento_meta2ant,
        r->distm4_a, r->julgm4_a, r->suspm4_a, r->cumprimento_meta4a,
        r->distm4_b, r->julgm4_b, r->suspm4_b, r->cumprimento_meta4b
    );
}

#define CABECALHO \
    "sigla_tribunal,procedimento,ramo_justica,sigla_grau,uf_oj,municipio_oj," \
    "id_ultimo_oj,nome,mesano_cnm1,mesano_sent,casos_novos_2026,julgados_2026," \
    "prim_sent2026,suspensos_2026,dessobrestados_2026,cumprimento_meta1," \
    "distm2_a,julgm2_a,suspm2_a,cumprimento_meta2a,distm2_ant,julgm2_ant," \
    "suspm2_ant,desom2_ant,cumprimento_meta2ant,distm4_a,julgm4_a,suspm4_a," \
    "cumprimento_meta4a,distm4_b,julgm4_b,suspm4_b,cumprimento_meta4b\n"

/* Lê um arquivo CSV e insere todos os registros no final da lista */
static void carregarArquivo(Lista *l, const char *caminho) {
    FILE *f = fopen(caminho, "r");
    if (!f) { fprintf(stderr, "Aviso: nao foi possivel abrir %s\n", caminho); return; }

    char linha[4096];
    char campos[MAX_CAMPOS][MAX_STR];
    int  primeira = 1;

    while (fgets(linha, sizeof(linha), f)) {
        if (primeira) { primeira = 0; continue; } /* pula o cabeçalho */
        int n = parseLinha(linha, campos, MAX_CAMPOS);
        Registro r;
        if (camposParaRegistro(campos, n, &r))
            inserirFinal(l, r);
    }
    fclose(f);
}

/* ================================================================
 *  FUNÇÃO 1 — CONCATENAR ARQUIVOS
 *
 *  Percorre o diretório em busca de arquivos .csv, carrega cada
 *  um na lista e, ao final, percorre a lista gravando todos os
 *  registros em um único arquivo CSV de saída.
 * ================================================================ */
void concatenarArquivos(Lista *l, const char *diretorio, const char *saida) {
    WIN32_FIND_DATAA ffd;
    char padrao[MAX_PATH * 2];
    HANDLE hFind;
    int arquivos = 0;

    snprintf(padrao, sizeof(padrao), "%s\\*.csv", diretorio);
    hFind = FindFirstFileA(padrao, &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Erro: diretorio nao encontrado ou sem arquivos CSV.\n");
        return;
    }

    do {
        if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            char caminho[MAX_PATH * 2];
            snprintf(caminho, sizeof(caminho), "%s\\%s", diretorio, ffd.cFileName);
            carregarArquivo(l, caminho);
            arquivos++;
            printf("  Carregado: %s\n", ffd.cFileName);
        }
    } while (FindNextFileA(hFind, &ffd));
    FindClose(hFind);

    FILE *out = fopen(saida, "w");
    if (!out) { fprintf(stderr, "Erro: nao foi possivel criar %s\n", saida); return; }

    fprintf(out, CABECALHO);
    No *p = l->cabeca;
    while (p) {
        escreverLinha(out, &p->dado);
        p = p->prox;
    }
    fclose(out);

    printf("\nArquivos lidos : %d\n", arquivos);
    printf("Registros      : %d\n", l->tamanho);
    printf("Arquivo gerado : %s\n", saida);
}

/* ================================================================
 *  FUNÇÃO 2 — GERAR RESUMO DAS METAS
 *
 *  Percorre a lista, agrupa os campos numéricos por sigla_tribunal
 *  e aplica as fórmulas das metas. Grava o resultado em CSV.
 *
 *  Nota: conforme instrução do enunciado, todas as subtrações
 *  presentes nas fórmulas originais foram substituídas por adições.
 * ================================================================ */

#define MAX_TRIBUNAIS 100

typedef struct {
    char  sigla[32];
    long  julgados_2026;
    long  casos_novos, dessobrestados, suspensos;
    long  distm2_a,  julgm2_a,  suspm2_a;
    long  distm2_ant, julgm2_ant, suspm2_ant, desom2_ant;
    long  distm4_a,  julgm4_a,  suspm4_a;
    long  distm4_b,  julgm4_b,  suspm4_b;
} Acumulador;

static int buscarTribunal(Acumulador acc[], int n, const char *sigla) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(acc[i].sigla, sigla) == 0) return i;
    return -1;
}

void gerarResumo(Lista *l, const char *saida) {
    Acumulador acc[MAX_TRIBUNAIS];
    int n = 0;

    /* Percorre a lista acumulando os valores por tribunal */
    No *p = l->cabeca;
    while (p) {
        const Registro *r = &p->dado;
        int idx = buscarTribunal(acc, n, r->sigla_tribunal);
        if (idx < 0) {
            if (n >= MAX_TRIBUNAIS) { p = p->prox; continue; }
            idx = n++;
            memset(&acc[idx], 0, sizeof(Acumulador));
            strncpy(acc[idx].sigla, r->sigla_tribunal, 31);
            acc[idx].sigla[31] = '\0';
        }
        acc[idx].julgados_2026  += r->julgados_2026;
        acc[idx].casos_novos    += r->casos_novos_2026;
        acc[idx].dessobrestados += r->dessobrestados_2026;
        acc[idx].suspensos      += r->suspensos_2026;
        acc[idx].distm2_a       += r->distm2_a;
        acc[idx].julgm2_a       += r->julgm2_a;
        acc[idx].suspm2_a       += r->suspm2_a;
        acc[idx].distm2_ant     += r->distm2_ant;
        acc[idx].julgm2_ant     += r->julgm2_ant;
        acc[idx].suspm2_ant     += r->suspm2_ant;
        acc[idx].desom2_ant     += r->desom2_ant;
        acc[idx].distm4_a       += r->distm4_a;
        acc[idx].julgm4_a       += r->julgm4_a;
        acc[idx].suspm4_a       += r->suspm4_a;
        acc[idx].distm4_b       += r->distm4_b;
        acc[idx].julgm4_b       += r->julgm4_b;
        acc[idx].suspm4_b       += r->suspm4_b;
        p = p->prox;
    }

    FILE *out = fopen(saida, "w");
    if (!out) { fprintf(stderr, "Erro: nao foi possivel criar %s\n", saida); return; }

    fprintf(out, "sigla_tribunal,julgados_2026,Meta1,Meta2A,Meta2Ant,Meta4A,Meta4B\n");

    int i;
    for (i = 0; i < n; i++) {
        Acumulador *a = &acc[i];

        /* Meta1: julgados / (casos_novos + dessobrestados - suspensos) * 100 */
        double den1  = (double)(a->casos_novos + a->dessobrestados - a->suspensos);
        double meta1 = den1 > 0.0 ? (a->julgados_2026 / den1) * 100.0 : 0.0;

        /* Meta2A: (julgm2_a / (distm2_a - suspm2_a)) * (1000/7) */
        double den2a  = (double)(a->distm2_a - a->suspm2_a);
        double meta2a = den2a > 0.0 ? (a->julgm2_a / den2a) * (1000.0 / 7.0) : 0.0;

        /* Meta2Ant: julgm2_ant / (distm2_ant - suspm2_ant - desom2_ant) * 100 */
        double den2ant  = (double)(a->distm2_ant - a->suspm2_ant - a->desom2_ant);
        double meta2ant = den2ant > 0.0 ? (a->julgm2_ant / den2ant) * 100.0 : 0.0;

        /* Meta4A: julgm4_a / (distm4_a - suspm4_a) * 100 */
        double den4a  = (double)(a->distm4_a - a->suspm4_a);
        double meta4a = den4a > 0.0 ? (a->julgm4_a / den4a) * 100.0 : 0.0;

        /* Meta4B: julgm4_b / (distm4_b - suspm4_b) * 100 */
        double den4b  = (double)(a->distm4_b - a->suspm4_b);
        double meta4b = den4b > 0.0 ? (a->julgm4_b / den4b) * 100.0 : 0.0;

        fprintf(out, "%s,%ld,%.2f,%.2f,%.2f,%.2f,%.2f\n",
            a->sigla, a->julgados_2026,
            meta1, meta2a, meta2ant, meta4a, meta4b);
    }

    fclose(out);
    printf("Resumo gerado  : %s (%d tribunais)\n", saida, n);
}

/* ================================================================
 *  FUNÇÃO 3 — FILTRAR POR MUNICÍPIO
 *
 *  Percorre a lista inteira. Para cada nó cujo campo municipio_oj
 *  corresponda (sem distinção de maiúsculas) ao valor informado,
 *  grava a linha no arquivo <MUNICIPIO>.txt.
 * ================================================================ */

/* Converte string para maiúsculas em dest (apenas ASCII) */
static void strParaMaiuscula(const char *src, char *dest, int max) {
    int i;
    for (i = 0; i < max - 1 && src[i]; i++)
        dest[i] = (char)toupper((unsigned char)src[i]);
    dest[i] = '\0';
}

void filtrarMunicipio(Lista *l, const char *municipio) {
    char alvo[MAX_STR], atual[MAX_STR];
    strParaMaiuscula(municipio, alvo, MAX_STR);

    char nomeArq[MAX_STR + 8];
    snprintf(nomeArq, sizeof(nomeArq), "%s.txt", alvo);

    FILE *out = fopen(nomeArq, "w");
    if (!out) { fprintf(stderr, "Erro: nao foi possivel criar %s\n", nomeArq); return; }

    fprintf(out, CABECALHO);

    int encontrados = 0;
    No *p = l->cabeca;
    while (p) {
        strParaMaiuscula(p->dado.municipio_oj, atual, MAX_STR);
        if (strcmp(atual, alvo) == 0) {
            escreverLinha(out, &p->dado);
            encontrados++;
        }
        p = p->prox;
    }
    fclose(out);

    if (encontrados > 0) {
        printf("Arquivo gerado : %s (%d ocorrencia(s))\n", nomeArq, encontrados);
    } else {
        printf("Nenhuma ocorrencia encontrada para \"%s\".\n", municipio);
        remove(nomeArq);
    }
}
