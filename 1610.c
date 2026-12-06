// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1610
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50589221
// Tentativa: 8
// Codigo Produzido dia: 06/10/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int destino;
    struct No *prox;
} No;

No *adj[10005]; // 5 amais para garantir e não muda muito no consumo da memoria.
int estado[10005];

void adicionarAresta(int u, int v) {
    No *novo = (No *)malloc(sizeof(No));
    novo->destino = v;
    novo->prox = adj[u];
    adj[u] = novo;
}

int temCiclo(int u) {
    estado[u] = 1;
    No *atual = adj[u];

    while (atual != NULL) {
        int v = atual->destino;
        if (estado[v] == 1) {
            return 1;
        }
        if (estado[v] == 0 && temCiclo(v)) {
            return 1; // Marca recusivamente os visitados para cada dependencia e tenta achar o original
            // Importante ser recursivo para imepdir uma situação tal que: 1 -> 3, 1 -> 2, 2 -> 3 levar flag como ciclo.
        }
        atual = atual->prox;
    }

    estado[u] = 2;
    return 0;
}

void liberarGrafo(int n) {
    for (int i = 1; i <= n; i++) {
        No *atual = adj[i];
        while (atual != NULL) {
            No *temp = atual;
            atual = atual->prox;
            free(temp);
        }
        adj[i] = NULL;
    }
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int n, m;
        scanf("%d %d", &n, &m);

        for (int i = 1; i <= n; i++) {
            adj[i] = NULL;
            estado[i] = 0;
        }

        for (int i = 0; i < m; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            adicionarAresta(a, b);
        }

        int ciclo = 0;
        for (int i = 1; i <= n; i++) {
            if (estado[i] == 0) {
                if (temCiclo(i)) {
                    ciclo = 1;
                    break;
                }
            }
        }

        if (ciclo) {
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }

        liberarGrafo(n);
    }

    return 0;
}
