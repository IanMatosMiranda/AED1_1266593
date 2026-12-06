// = = = = = = = = = = = = = = = = = = = = = = = = = = //
// Nome: Ian Alvares de Matos Miranda
// Materia: AED I
// Numero do Problema: 1076
// Judge Run: https://judge.beecrowd.com/pt/runs/code/50589338
// Tentativa: 2
// Codigo Produzido dia: 06/12/2026
// = = = = = = = = = = = = = = = = = = = = = = = = = = //

#include <stdio.h>

int adj[50][50]; // Maximo de 50 Nós diferentes no labirinto
int visitado[50]; // Marcar os nós visitados
int movimentos;

void dfs(int u, int v) {
    visitado[u] = 1;
    for (int i = 0; i < v; i++) {
        if (adj[u][i] && !visitado[i]) {
            movimentos++; // Ida
            dfs(i, v);
            movimentos++; // Volta
        }
    }
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int inicio, v, a;
        scanf("%d", &inicio);
        scanf("%d %d", &v, &a);

        for (int i = 0; i < v; i++) {
            visitado[i] = 0; // Zera os grafos visitados
            for (int j = 0; j < v; j++) {
                adj[i][j] = 0; // Zera a matriz de adjunto para os grafos
            }
        }

        for (int i = 0; i < a; i++) {
            int x, y;
            scanf("%d %d", &x, &y);
            adj[x][y] = 1;
            adj[y][x] = 1;
        }

        movimentos = 0;
        dfs(inicio, v);

        printf("%d\n", movimentos);
    }

    return 0;
}
