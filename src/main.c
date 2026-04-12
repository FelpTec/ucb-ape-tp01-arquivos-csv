/*
 * main.c — Interface do usuário para o TP01
 * UCB · Algoritmos e Programação Estruturada · 2026
 *
 * Fluxo:
 *   1. O usuário carrega a base via opção 1 (concatenar), que
 *      popula a lista e gera o CSV concatenado.
 *   2. Com a lista em memória, as opções 2 e 3 podem ser usadas.
 */

#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Diretório padrão da base de dados (relativo ao executável) */
#define DIR_PADRAO "base_de_dados\\Base de Dados"

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void imprimirMenu(void) {
    printf("+-----------------------------------------+\n");
    printf("|   TP01 - Manipulando Arquivos CSV        |\n");
    printf("|   UCB - APE 2026                         |\n");
    printf("+-----------------------------------------+\n");
    printf("| 1. Concatenar arquivos                   |\n");
    printf("| 2. Gerar resumo das metas                |\n");
    printf("| 3. Filtrar por municipio                 |\n");
    printf("| 0. Sair                                  |\n");
    printf("+-----------------------------------------+\n");
    printf("Opcao: ");
}

int main(void) {
    Lista *lista    = criarLista();
    int    carregado = 0;
    int    opcao;

    do {
        printf("\n");
        imprimirMenu();
        scanf("%d", &opcao);
        limparBuffer();
        printf("\n");

        switch (opcao) {

            /* ---- 1. CONCATENAR ---- */
            case 1: {
                char dir[512];
                printf("Diretorio com os CSVs\n");
                printf("[ENTER para usar '%s']: ", DIR_PADRAO);
                fgets(dir, sizeof(dir), stdin);
                dir[strcspn(dir, "\n")] = '\0';
                if (strlen(dir) == 0)
                    strncpy(dir, DIR_PADRAO, sizeof(dir) - 1);

                /* Reinicia a lista se já havia dados */
                if (carregado) {
                    destruirLista(lista);
                    lista = criarLista();
                }

                concatenarArquivos(lista, dir, "concatenado.csv");
                carregado = (lista->tamanho > 0);
                break;
            }

            /* ---- 2. RESUMO DAS METAS ---- */
            case 2: {
                if (!carregado) {
                    printf("Execute a opcao 1 primeiro para carregar os dados.\n");
                    break;
                }
                gerarResumo(lista, "resumo_metas.csv");
                break;
            }

            /* ---- 3. FILTRAR POR MUNICÍPIO ---- */
            case 3: {
                if (!carregado) {
                    printf("Execute a opcao 1 primeiro para carregar os dados.\n");
                    break;
                }
                char municipio[MAX_STR];
                printf("Nome do municipio: ");
                fgets(municipio, sizeof(municipio), stdin);
                municipio[strcspn(municipio, "\n")] = '\0';
                filtrarMunicipio(lista, municipio);
                break;
            }

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    destruirLista(lista);
    return 0;
}
