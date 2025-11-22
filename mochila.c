//Carlos Eduardo Brandão Costa 202504172191
//Douglas Nunes Lopes 202502592558
//Theo Sobral e Sica 202503184496

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITENS 10

// Estrutura que representa um item da mochila
typedef struct {
    char nome[30];
    char tipo[20];
    int qtd;
    int prioridade; // 1 a 5
} Item;

// Enum para critérios de ordenação
typedef enum {
    POR_NOME = 1,
    POR_TIPO,
    POR_PRIORIDADE
} Criterio;

// Ordenação com Insertion Sort
int ordenar(Item v[], int n, Criterio c) {
    int comp = 0;
    for (int i = 1; i < n; i++) {
        Item chave = v[i];
        int j = i - 1;
        while (j >= 0) {
            int cmp = 0;
            if (c == POR_NOME) cmp = strcmp(chave.nome, v[j].nome);
            else if (c == POR_TIPO) cmp = strcmp(chave.tipo, v[j].tipo);
            else cmp = chave.prioridade - v[j].prioridade;

            comp++;
            if (cmp < 0) {
                v[j+1] = v[j];
                j--;
            } else break;
        }
        v[j+1] = chave;
    }
    return comp;
}

// Busca binária por nome (só funciona se estiver ordenado por nome)
int buscaBinaria(Item v[], int n, char nome[]) {
    int ini = 0, fim = n - 1;
    while (ini <= fim) {
        int meio = (ini + fim) / 2;
        int cmp = strcmp(nome, v[meio].nome);
        if (cmp == 0) return meio;
        else if (cmp < 0) fim = meio - 1;
        else ini = meio + 1;
    }
    return -1;
}

int main() {
    Item mochila[MAX_ITENS];
    int qtdItens = 0;
    int op;
    bool ordenadoNome = false;

    do {
        // Menu principal
        printf("\n--- Mochila ---\n");
        printf("1-Adicionar\n2-Remover\n3-Listar\n4-Busca sequencial\n5-Ordenar\n6-Busca binaria\n0-Sair\n");
        scanf("%d", &op);

        if (op == 1) { // Adicionar item
            if (qtdItens < MAX_ITENS) {
                printf("Nome: "); scanf("%s", mochila[qtdItens].nome);
                printf("Tipo: "); scanf("%s", mochila[qtdItens].tipo);
                printf("Qtd: "); scanf("%d", &mochila[qtdItens].qtd);
                printf("Prioridade (1-5): "); scanf("%d", &mochila[qtdItens].prioridade);
                qtdItens++;
                ordenadoNome = false;
            } else printf("Mochila cheia!\n");
        }
        else if (op == 2) { // Remover item
            char nome[30];
            printf("Nome do item: "); scanf("%s", nome);
            int achou = 0;
            for (int i = 0; i < qtdItens; i++) {
                if (strcmp(mochila[i].nome, nome) == 0) {
                    for (int j = i; j < qtdItens-1; j++) mochila[j] = mochila[j+1];
                    qtdItens--; achou = 1;
                    printf("Removido!\n"); break;
                }
            }
            if (!achou) printf("Nao achei.\n");
            ordenadoNome = false;
        }
        else if (op == 3) { // Listar itens
            printf("\nNome\tTipo\tQtd\tPrioridade\n");
            for (int i = 0; i < qtdItens; i++) {
                printf("%s\t%s\t%d\t%d\n", mochila[i].nome, mochila[i].tipo, mochila[i].qtd, mochila[i].prioridade);
            }
        }
        else if (op == 4) { // Busca sequencial
            char nome[30];
            printf("Buscar: "); scanf("%s", nome);
            int achou = 0;
            for (int i = 0; i < qtdItens; i++) {
                if (strcmp(mochila[i].nome, nome) == 0) {
                    printf("Achei: %s %s %d %d\n", mochila[i].nome, mochila[i].tipo, mochila[i].qtd, mochila[i].prioridade);
                    achou = 1; break;
                }
            }
            if (!achou) printf("Nao achei.\n");
        }
        else if (op == 5) { // Ordenar
            int c;
            printf("Ordenar por (1-Nome,2-Tipo,3-Prioridade): ");
            scanf("%d", &c);
            int comp = ordenar(mochila, qtdItens, c);
            printf("Ordenado! Comparacoes: %d\n", comp);
            ordenadoNome = (c == POR_NOME);
        }
        else if (op == 6) { // Busca binária
            if (!ordenadoNome) printf("Precisa estar ordenado por nome!\n");
            else {
                char nome[30];
                printf("Buscar: "); scanf("%s", nome);
                int pos = buscaBinaria(mochila, qtdItens, nome);
                if (pos != -1) printf("Achei: %s %s %d %d\n", mochila[pos].nome, mochila[pos].tipo, mochila[pos].qtd, mochila[pos].prioridade);
                else printf("Nao achei.\n");
            }
        }
    } while (op != 0);

    return 0;
