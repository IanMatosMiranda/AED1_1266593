// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1466
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50586160
// Tentativa: 2
// Codigo Produzido dia: 06/10/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(int valor) {
    No *raiz = malloc(sizeof(No));
    raiz->valor = valor;
    raiz->esq = NULL;
    raiz->dir = NULL;
    return raiz;
}

No* inserir(No *raiz, int valor) {
    if (raiz == NULL) return criarNo(valor);
    if (valor < raiz->valor) raiz->esq = inserir(raiz->esq, valor);
    else raiz->dir = inserir(raiz->dir, valor);
    return raiz;
}

void liberar(No *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
}

void BFS(No *raiz) {
    if (raiz == NULL) return;
    
    No *fila[505];
    int inicio = 0, fim = 0;

    fila[fim++] = raiz;

    int primeiro = 1; // Para formatação do Beecrowd
    while (inicio < fim) {
        No *atual = fila[inicio++];

        if (primeiro) {
            printf("%d", atual->valor);
            primeiro = 0;
        } else {
            printf(" %d", atual->valor);
        }

        if (atual->esq != NULL) fila[fim++] = atual->esq;
        if (atual->dir != NULL) fila[fim++] = atual->dir;    
    }
    printf("\n");
}

int main() {
    int c, n, valor;
    scanf("%d", &c);

    for (int i = 1; i <= c; i++) {
        No *raiz = NULL;
        scanf("%d", &n);

        for (int j = 0; j < n; j++) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", i);
        BFS(raiz);
        printf("\n");

        liberar(raiz);
    }

    return 0;
}
